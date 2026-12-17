#!/bin/sh
set -eu

cd "$(dirname "$0")/../.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT HUP INT TERM
cc=${CC:-gcc}
cxx=${CXX:-g++}
ld=${LD:-ld}
nm=${NM:-nm}
c_flags='-Wall -Wextra -Werror -pedantic-errors -ffreestanding -fno-builtin'
find Src/hps -name '*.c' | sort > "$work/sources"
find Inc/hps -name '*.h' | sort > "$work/headers"

for std in ${HPS_C_STANDARDS:-c89 iso9899:199409 c99 c11 c17 c23}; do
    mkdir "$work/$std"
    while IFS= read -r source; do
        object=$(printf '%s' "$source" | tr '/' '_')
        "$cc" -std="$std" $c_flags -Os -IInc -c "$source" -o "$work/$std/$object.o"
    done < "$work/sources"
    "$ld" -r "$work/$std/"*.o -o "$work/$std/core.obj"
    "$nm" -u "$work/$std/core.obj" > "$work/$std/undefined"
    if test -s "$work/$std/undefined"; then
        cat "$work/$std/undefined" >&2
        exit 1
    fi

    while IFS= read -r header; do
        printf '#include "%s"\nint hps_header_probe;\n' "${header#Inc/}" |
            "$cc" -x c -std="$std" $c_flags -IInc -fsyntax-only -
    done < "$work/headers"

    "$cc" -std="$std" $c_flags -IInc tests/hps/test_iso8583_portability.c \
        "$work/$std/core.obj" -o "$work/$std/iso8583"
    "$work/$std/iso8583"
    "$cc" -std="$std" $c_flags -IInc tests/hps/test_cstr_format.c \
        "$work/$std/core.obj" -o "$work/$std/cstr"
    "$work/$std/cstr"
    "$cc" -std="$std" $c_flags -IInc tests/hps/test_enum_traits.c \
        "$work/$std/core.obj" -o "$work/$std/enum_traits"
    "$work/$std/enum_traits"
    "$cc" -std="$std" $c_flags -IInc tests/hps/test_utilities.c "$work/$std/core.obj" -o "$work/$std/utilities"
    "$work/$std/utilities"
    printf 'PASS %s: HPS objects, public headers and ISO 8583, C-string enum traits and utility tests\n' "$std"
done

for std in ${HPS_CXX_STANDARDS-c++98 c++11 c++14 c++17 c++20 c++23}; do
    while IFS= read -r header; do
        printf '#include "%s"\nint hps_header_probe;\n' "${header#Inc/}" |
            "$cxx" -x c++ -std="$std" -pedantic-errors -IInc -fsyntax-only -
    done < "$work/headers"
    printf 'PASS %s: HPS public headers\n' "$std"
done

for header in Src/hps/cache/cache_internal.h Src/hps/iso8583/iso8583_internal.h Src/hps/memory/hps_region_internal.h; do
    printf '#include "%s"\nint hps_header_probe;\n' "$header" |
        "$cc" -x c -std=c89 $c_flags -I. -IInc -fsyntax-only -
done
printf 'PASS: HPS implementation headers support direct includes\n'

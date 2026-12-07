#!/bin/sh
# GCC/binutils audit. The isolated include tree contains only HPS and compiler headers.
set -eu
cd "$(dirname "$0")/../.."
CC=${CC:-gcc}
CXX=${CXX:-g++}
LD=${LD:-$("$CC" -print-prog-name=ld)}
NM=${NM:-$("$CC" -print-prog-name=nm)}
c_modes=${HPS_C_STANDARDS-'c89 c99 c11 c17 c23'}
cpp_modes=${HPS_CXX_STANDARDS-'c++98 c++11 c++14 c++17 c++20 c++23'}
run_abi=${HPS_RUN_ABI:-1}
opt=${HPS_AUDIT_OPT:--O2}
cflags=${HPS_AUDIT_CFLAGS-}
ldflags=${HPS_AUDIT_LDFLAGS-}
compiler_headers=$("$CC" -print-file-name=include)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/inc" "$tmp/objects"
cp -R Inc/hps "$tmp/inc/"
find Inc/hps Src/hps -type f \( -name '*.h' -o -name '*.c' -o -name '*.inc' \) | sort > "$tmp/files"
find Inc/hps -type f -name '*.h' | sort > "$tmp/headers"
find Src/hps -type f -name '*.c' | sort > "$tmp/sources"

# Project policy covers direct includes. Compiler-supplied headers may have private helpers.
while IFS= read -r file; do
    awk '/^[[:space:]]*#[[:space:]]*include[[:space:]]*</ &&
         !/<(stddef|stdint|stdbool|stdarg)\.h>/ {print FILENAME ":" FNR ": " $0; bad=1}
         END {exit bad}' "$file"
done < "$tmp/files"

compile() {
    "$compiler" -std="$mode" -pedantic-errors -Wall -Wextra -Werror "$opt" \
        -ffreestanding -fno-builtin $cflags -nostdinc -isystem "$compiler_headers" \
        -I"$tmp/inc" "$@"
}

headers() {
    while IFS= read -r header; do
        printf '#include "%s"\nint hps_header_probe(void);\n' "${header#Inc/}" |
            compile -x "$language" -fsyntax-only -
    done < "$tmp/headers"
    # Check deliberate failures separately. A broken header also fails the positive probes.
    for declaration in 'HPS_STATIC_ASSERT(must_fail, 0);' \
        'void f(int n) { HPS_STATIC_ASSERT(must_be_constant, n); }' \
        'void f(void) { char a[2], b[4]; (void)hps_copy_obj(a,b); }'; do
        if printf '#include "hps/base/hps_common.h"\n#include "hps/memory/hps_memory.h"\n%s\n' "$declaration" |
              compile -x "$language" -fsyntax-only - 2>"$tmp/negative.log"; then
            echo "Expected compile-time rejection in $mode: $declaration" >&2
            exit 1
        fi
    done
}

closed() {
    "$NM" -u "$1" > "$tmp/undefined"
    if test -s "$tmp/undefined"; then
        echo "Unresolved symbols in $mode:" >&2
        cat "$tmp/undefined" >&2
        exit 1
    fi
}

compiler=$CC
language=c
for mode in $c_modes; do
    headers
    count=0
    while IFS= read -r src; do
        count=$((count + 1))
        if test "$mode:$src" = c89:Src/hps/iso8583/iso8583_engine.c; then
            (mode=c99; compile -c "$src" -o "$tmp/objects/$count.o")
        else
            compile -c "$src" -o "$tmp/objects/$count.o"
        fi
    done < "$tmp/sources"
    "$LD" $ldflags -r -o "$tmp/core.o" "$tmp"/objects/*.o
    closed "$tmp/core.o"
    echo "PASS: $mode, $count core objects, public headers and zero undefined symbols"
done
test -f "$tmp/core.o" || { echo "Select at least one C standard" >&2; exit 1; }

compiler=$CXX
language=c++
if test -n "$cpp_modes"; then compiler_headers=$("$CXX" -print-file-name=include); fi
for mode in $cpp_modes; do
    headers
    compile -fno-exceptions -fno-rtti -c tests/hps/test_memory_abi.cpp -o "$tmp/cpp.o"
    "$LD" $ldflags -r "$tmp/core.o" "$tmp/cpp.o" -o "$tmp/abi.o"
    closed "$tmp/abi.o"
    if test "$run_abi" = 1; then
        printf 'int hps_memory_abi_test(void); int main(void) { return hps_memory_abi_test(); }\n' |
            "$CC" $cflags -x c - -x none "$tmp/abi.o" -o "$tmp/run_abi"
        "$tmp/run_abi"
        echo "PASS: $mode public headers, C linkage and native execution"
    else
        echo "PASS: $mode public headers and C linkage"
    fi
done

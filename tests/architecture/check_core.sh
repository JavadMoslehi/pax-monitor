#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
mkdir "$d/compiler"
cp "$("$cc" -print-file-name=include)/stdarg.h" "$d/compiler/"
for f in $(find Src/hps -name '*.c' | sort); do
    "$cc" -IInc -nostdinc -isystem "$d/compiler" -DHPS_STDDEF_USE_FALLBACK=1 \
        -DHPS_STDINT_USE_FALLBACK=1 -ffreestanding -fno-builtin -std=c89 \
        -Wall -Wextra -Werror -pedantic-errors -Os -c "$f" -o "$d/$(echo "$f" | tr / _).o"
done
ld -r "$d"/*.o -o "$d/core.obj"
nm -u "$d/core.obj" >"$d/undefined"
if test -s "$d/undefined"; then cat "$d/undefined"; exit 1; fi
echo 'PASS C89 HPS with compiler stdarg only and no unresolved symbols'

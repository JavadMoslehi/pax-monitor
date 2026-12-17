#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
mkdir "$d/compiler"
cp "$("$cc" -print-file-name=include)/stdarg.h" "$d/compiler/"
# Prevent a second string implementation or an alias in any production layer.
if grep -Ern '(^|[^[:alnum:]_])string_(copy|length|is_empty|has_content|is_decimal|concatenate|get_empty_space)([^[:alnum:]_]|$)' \
    --include='*.c' --include='*.h' Inc Src; then
    echo "Use the canonical hps_cstr API" >&2
    exit 1
fi
# Do not leak poison pragmas into public headers or SDK translation units.
cat >"$d/forbidden.h" <<'HEADER'
#pragma GCC poison rand srand system abort exit setjmp longjmp
HEADER
cat >"$d/heap.h" <<'HEADER'
/* The existing ops ABI has callback members named malloc, free, etc. */
#include "hps/memory/hps_allocator_ops.h"
#pragma GCC poison malloc calloc realloc free
HEADER
for f in $(find Src/hps -name '*.c' | sort); do
    "$cc" -IInc -nostdinc -isystem "$d/compiler" -DHPS_STDDEF_USE_FALLBACK=1 \
        -DHPS_STDINT_USE_FALLBACK=1 -ffreestanding -fno-builtin -std=c89 \
        -Wall -Wextra -Werror -pedantic-errors -Wconversion -Wsign-conversion \
        -Wshadow -Wcast-align -Wstrict-prototypes -Wmissing-prototypes \
        -Wundef -Wstrict-aliasing=2 -fno-common -include "$d/forbidden.h" -Os -c "$f" -o "$d/$(echo "$f" | tr / _).o"
    # Separate pass so the forced ops include cannot hide missing dependencies.
    # Only the adapter accesses the named callbacks. Its imports are checked by nm.
    if test "$f" != Src/hps/memory/hps_allocator.c; then
        "$cc" -IInc -std=c89 -ffreestanding -fno-builtin -Werror -pedantic-errors \
            -include "$d/heap.h" -fsyntax-only "$f"
    fi
done
ld -r "$d"/*.o -o "$d/core.obj"
nm -u "$d/core.obj" >"$d/undefined"
if test -s "$d/undefined"; then cat "$d/undefined"; exit 1; fi
echo 'PASS C89 HPS with compiler stdarg only and no unresolved symbols'

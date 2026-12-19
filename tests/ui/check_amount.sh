#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
"$cc" -std=c89 -pedantic-errors -Wall -Wextra -Werror -IInc -ffunction-sections \
    -Wl,--gc-sections tests/ui/test_amount.c Src/hps/ui/hps_menu.c Src/hps/memory/hps_mem.c Src/hps/base/hps_policy.c -o "$d/amount"
"$d/amount"
echo 'PASS amount input, grouping and backspace'
cat >"$d/posapi.h" <<'STUB'
void ScrClrLine(unsigned char top, unsigned char bottom);
int CLcdBgDrawGif(int x, int y, char *name);
STUB
"$cc" -std=gnu99 -I"$d" -IInc -ffunction-sections -Wl,--gc-sections \
    tests/ui/test_prompt.c Src/pal/ui/pal_display.c -o "$d/prompt"
"$d/prompt"
echo 'PASS amount redraw keeps both physical prompt lines'

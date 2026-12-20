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
cat >>"$d/posapi.h" <<'STUB'
typedef unsigned char uchar;
typedef unsigned short ushort;
void BeepF(uchar mode, ushort duration);
void Beep(void);
int SystemInit(void);
void Reboot(void);
void PowerOff(void);
void SysIdle(void);
int SysSleep(uchar *);
int BatteryCheck(void);
void ReadSN(uchar *);
int ReadVerInfo(uchar *);
int GetTermInfo(uchar *);
void PciGetRandom(uchar *);
STUB
for mode in -DRELEASE=1 -DPOS_DEBUG_FOLLOWUP=1; do
    "$cc" -std=gnu99 "$mode" -I"$d" -IInc -ffunction-sections -Wl,--gc-sections \
        tests/ui/test_tones.c Src/pal/monitor/pal_system.c Src/pal/ui/pal_display.c -o "$d/tones"
    "$d/tones"
done
echo 'PASS mobile number, voucher count and Debug/Release tone requests'

#!/bin/sh
set -eu
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
# Preprocessor-only vendor stub. This test does not link Monitor firmware.
touch "$d/posapi.h"
for unit in Src/pal/monitor/pal_system.c Src/pal/monitor/pal_serial.c Src/app/startup/event_management.c Src/app/customer/customer.c Src/app/menu/app_menu.c Src/pal/ui/pal_display.c; do
    ${CC:-cc} -IInc -I"$d" -DRELEASE=1 -std=gnu99 -E -P "$unit" > "$d/$(basename "$unit")"
done
grep -Fq 'BeepF(' "$d/pal_system.c"
grep -Fq 'pal_system_beep_freq(4, 200)' "$d/customer.c"
grep -Fq 'display_beep_not_ok();' "$d/customer.c"
grep -Fq 'pal_system_beep_freq(0, 400)' "$d/pal_display.c"
if grep -E '9600,8,n,1|pal_serial_send\(pal_serial_usb_channel|USB debug logging enabled|menu_attach_followup_tests|terminal_config_debug_followup\(' "$d"/*.c; then exit 1; fi
grep -Fq 'Release|Win32.ActiveCfg = Release|Win32' PosApp.sln
grep -Fq 'Release|Win32.Build.0 = Release|Win32' PosApp.sln
grep -Fq 'BUILD_DEFINE = -DRELEASE=1' makefile
test "$(grep -Fc 'arm-elf-gcc $(BUILD_DEFINE)' targets/pax_monitor/target.mk)" = 5
echo 'PASS release mapping, USB logger guards, transaction sounds and follow-up guards'

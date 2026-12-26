#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
flags="Src/app/i18n/text.c Src/app/i18n/language.c Src/hps/i18n/hps_i18n.c -IInc -std=gnu99 -fcommon -ffunction-sections -fdata-sections -Wl,--gc-sections"
$cc $flags -DRELEASE Src/service/transaction_flow.c -pthread tests/architecture/test_exchange.c Src/service/payment_exchange.c \
    Src/pal/posix/pal_posix_sync.c Src/hps/sync/hps_sync.c Src/hps/memory/hps_byte_buffer.c \
    Src/hps/memory/hps_mem.c -o "$d/exchange"
"$d/exchange"
echo 'PASS alternate switch, error paths and 4000 exchanges'
$cc $flags -DRELEASE tests/architecture/test_match.c Src/app/protocol/monitor_ecd_bridge.c \
    Src/hps/string/cstr.c Src/hps/memory/hps_mem.c -o "$d/match"
"$d/match"
echo 'PASS ECD STAN and TID correlation'
$cc $flags -DPOS_DEBUG_FOLLOWUP=1 Src/service/transaction_flow.c tests/ecd/test_followup_once.c Src/app/tx/transaction.c \
    Src/app/config/terminal_config.c -o "$d/follow"
"$d/follow"
echo 'PASS one-shot follow-up'
$cc $flags -DRELEASE tests/architecture/test_flow.c Src/service/transaction_flow.c \
    Src/app/tx/transaction.c Src/hps/memory/hps_mem.c Src/hps/string/cstr.c \
    -o "$d/flow"
"$d/flow"
echo 'PASS transaction roles, follow-up mapping, config, checkpoint isolation and retries'
$cc $flags -DRELEASE Src/service/transaction_flow.c tests/architecture/test_fifo.c Src/app/terminal/followup_queue.c \
    Src/app/tx/transaction.c Src/hps/memory/hps_mem.c Src/hps/memory/hps_byte_buffer.c \
    Src/hps/string/cstr.c Src/hps/base/hps_policy.c -o "$d/fifo"
(cd "$d" && ./fifo && ! grep -a -q FAKE_TRACK_SENTINEL Q0220 Q0420 && ./fifo restart)
echo 'PASS persistent FIFO, restart, duplicate, short write, failed correlation, retry, capacity and corruption'
for std in c89 c99; do
    $cc -IInc -std="$std" -pedantic-errors -fsyntax-only Src/app/log/debug.c Src/hal/device/hal_debug.c
    $cc -IInc -std="$std" -pedantic-errors -DRELEASE -fsyntax-only Src/app/log/debug.c Src/hal/device/hal_debug.c
done
echo 'PASS C89 and C99 debug/release syntax'
sh tests/ecd/check_purchase.sh
echo 'PASS ECD purchase'
python3 tests/architecture/check_layers.py

$cc -IInc -std=c89 -pedantic-errors -Wall -Wextra -Werror tests/architecture/test_model.c \
    Src/pal/monitor/pal_model.c Src/hps/base/hps_object_text.c -o "$d/model"
"$d/model"
echo 'PASS Monitor model matrix'
$cc $flags -DRELEASE tests/architecture/test_apdu.c Src/hal/card/hal_*apdu.c \
    Src/hps/memory/hps_mem.c -o "$d/apdu"
"$d/apdu"
echo 'PASS APDU reset and command bounds'
$cc $flags -DRELEASE tests/architecture/test_mobile.c Src/app/terminal/terminal.c Src/service/mobile_link.c \
    Src/hps/string/cstr.c Src/hps/memory/hps_mem.c -o "$d/mobile"
"$d/mobile"
"$d/mobile" sim
"$d/mobile" ppp
echo 'PASS simulated modem startup, PPP timing, signal expiry and icon recovery'

mkdir "$d/include"
for layer in hal pal hps diagnostics build; do
    ln -s "$PWD/Inc/$layer" "$d/include/$layer"
done
for header in Inc/hal/*/*.h Inc/pal/*/*.h; do
    printf '#include "%s"\n' "${header#Inc/}" | "$cc" -I"$d/include" -std=gnu99 -fsyntax-only -x c -
done
for mode in -DRELEASE -DPOS_DEBUG_FOLLOWUP=1; do
    "$cc" -I"$d/include" -std=gnu99 "$mode" -fsyntax-only Src/hal/*/*.c
    "$cc" -IInc -std=gnu99 "$mode" -fsyntax-only Src/service/*.c Src/app/menu/menu_render.c Src/app/ui/wifi_setup.c
done
echo 'PASS independent HAL and PAL headers, isolated HAL, service and UI syntax'
sh tests/i18n/check.sh
sh tests/barcode/check.sh

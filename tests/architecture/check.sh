#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
flags="-IInc -std=gnu99 -fcommon -ffunction-sections -fdata-sections -Wl,--gc-sections"
$cc $flags -DRELEASE -pthread tests/architecture/test_exchange.c Src/service/payment_exchange.c \
    Src/pal/posix/pal_posix_sync.c Src/hps/sync/hps_sync.c Src/hps/memory/hps_byte_buffer.c \
    Src/hps/memory/hps_mem.c -o "$d/exchange"
"$d/exchange"
echo 'PASS alternate switch, error paths and 4000 exchanges'
$cc $flags -DRELEASE tests/architecture/test_match.c Src/app/protocol/monitor_ecd_bridge.c \
    Src/hps/string/cstr.c Src/hps/memory/hps_mem.c -o "$d/match"
"$d/match"
echo 'PASS ECD STAN and TID correlation'
$cc $flags -DPOS_DEBUG_FOLLOWUP=1 tests/ecd/test_followup_once.c Src/app/tx/transaction.c \
    Src/app/config/terminal_config.c -o "$d/follow"
"$d/follow"
echo 'PASS one-shot follow-up'
for std in c89 c99; do
    $cc -IInc -std="$std" -pedantic-errors -fsyntax-only Src/app/log/debug.c Src/hal/device/hal_debug.c
    $cc -IInc -std="$std" -pedantic-errors -DRELEASE -fsyntax-only Src/app/log/debug.c Src/hal/device/hal_debug.c
done
echo 'PASS C89 and C99 debug/release syntax'
sh tests/ecd/check_purchase.sh
echo 'PASS ECD purchase'
python3 tests/architecture/check_layers.py

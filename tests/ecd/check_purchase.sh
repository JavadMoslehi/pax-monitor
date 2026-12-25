#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
${CC:-gcc} -std=gnu99 -DRELEASE -ffunction-sections -fdata-sections -IInc \
    tests/ecd/test_purchase.c Src/app/tx/venon.c Src/app/ecd/*.c Src/hps/iso8583/*.c \
    Src/hps/container/*.c Src/hps/string/*.c Src/hps/base/hps_policy.c \
    Src/hps/encoding/hps_hex.c Src/hps/encoding/hps_number_text.c \
    Src/hps/memory/hps_mem.c Src/hps/memory/hps_byte_buffer.c \
    -Wl,--gc-sections -o "$work/purchase"
"$work/purchase"

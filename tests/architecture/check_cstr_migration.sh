#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
"$cc" -IInc -std=gnu99 -DRELEASE -fcommon -ffunction-sections -fdata-sections \
    -Werror -Wl,--gc-sections tests/architecture/test_cstr_migration.c \
    Src/app/tx/transaction.c Src/app/config/terminal_config.c \
    Src/hps/string/cstr.c Src/hps/memory/hps_mem.c -o "$d/check"
"$d/check"
echo 'PASS amount and key padding, capacity and signed length checks'

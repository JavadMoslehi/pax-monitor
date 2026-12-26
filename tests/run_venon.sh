#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cc=${CC:-gcc}
# Simulate ARM tail padding on the host without changing the product headers.
if [ "${VENON_TEST_PADDED:-0}" = 1 ]; then
  mkdir -p "$tmp/app/tx"
  sed 's/^typedef struct {/typedef struct __attribute__((aligned(4))) {/' \
    Inc/app/tx/venon.h > "$tmp/app/tx/venon.h"
  echo 'typedef char padded_venon_must_be_16[(sizeof(venon_t)==16u)?1:-1];' > "$tmp/size_check.inc"
  printf '#include "app/tx/venon.h"\n#include "size_check.inc"\n' | \
    "$cc" -I"$tmp" -IInc -std=c89 -pedantic-errors -x c -fsyntax-only -
fi
"$cc" -std=c89 -pedantic-errors -Wall -Wextra -Werror -I"$tmp" -IInc -fsyntax-only \
  Src/app/tx/venon.c Src/app/tx/transaction_storage.c
# Drive the actual private submenu entry through a test-only wrapper.
cat Src/app/menu/app_menu.c > "$tmp/menu.c"
cat >> "$tmp/menu.c" <<'EOF'

menu_result test_enter_venon(void) { return menu_venon(NULL, 0u); }
unsigned int test_menu_usage(void) { return menu_pool_stats().used; }
EOF
for config in -DRELEASE=1 -DPOS_DEBUG_FOLLOWUP=1; do
echo "Testing $config"
"$cc" -I"$tmp" -IInc "$config" -E -P Src/app/menu/app_menu.c > "$tmp/menu.i"
grep -Eq 'TXT_ID_VENON[ )]*, *menu_venon,' "$tmp/menu.i"
grep -q 'menu_customer_purchase_with_id, obj, obj_size' "$tmp/menu.i"
"$cc" -std=gnu99 -I"$tmp" -IInc "$config" \
  -fcommon -ffunction-sections -fdata-sections -Wl,--gc-sections -O1 -g \
  -Werror=implicit-function-declaration ${CFLAGS:-} tests/venon_test.c "$tmp/menu.c" \
  Src/hps/ui/hps_menu.c Src/app/tx/venon.c Src/app/tx/transaction_storage.c Src/service/transaction_flow.c \
  Src/app/tx/transaction.c Src/app/customer/customer_venon.c Src/service/payment_exchange.c \
  Src/app/protocol/monitor_ecd_bridge.c Src/app/crypto/des_block.c Src/app/ecd/*.c \
  Src/hps/iso8583/*.c Src/hps/memory/*.c Src/hps/encoding/*.c Src/hps/string/*.c \
  Src/app/time/date_time.c Src/hps/time/hps_datetime.c Src/hps/sync/hps_sync.c Src/hps/container/hps_bytes_view.c Src/hps/container/hps_str_view.c Src/hps/container/hps_fixed_vec.c Src/hps/container/hps_bitmap.c Src/hps/base/*.c \
  -o "$tmp/venon"
"$tmp/venon"
done

#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
CC=${CC:-gcc}
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
OUT=${OUT:-"$tmp/test_sync_timer"}
SRC_SYNC=Src/pal/posix/pal_posix_sync.c
LDFLAGS=-pthread
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*) SRC_SYNC=Src/pal/win32/pal_win32_sync.c; LDFLAGS="" ;;
esac

"$CC" -std=c99 -pedantic -Wall -Wextra -Werror -O2 -IInc \
  Src/hps/memory/hps_mem.c Src/hps/sync/hps_sync.c Src/hps/memory/hps_mempool.c \
  Src/hps/time/hps_monotonic.c Src/hps/time/hps_timeout.c Src/hps/time/hps_timer.c \
  Src/hps/container/hash_map.c Src/hps/container/hash_map_result.c \
  Src/hps/cache/cache.c Src/hps/cache/cache_result.c Src/hps/cache/memory_store.c \
  "$SRC_SYNC" tests/hps/test_sync_timer.c $LDFLAGS -o "$OUT"
"$OUT"

"$CC" -std=c89 -pedantic-errors -Wall -Wextra -Werror -O2 -IInc \
  Src/hps/memory/hps_mem.c Src/hps/memory/hps_region.c tests/hps/test_memory.c -o "$tmp/test_memory"
"$tmp/test_memory"

"$CC" -std=c89 -pedantic-errors -Wall -Wextra -Werror -O2 -IInc \
  Src/hps/memory/hps_mem.c Src/hps/encoding/hps_bcd.c tests/hps/test_bcd.c -o "$tmp/test_bcd"
"$tmp/test_bcd"

"$CC" -std=c99 -pedantic-errors -Wall -Wextra -Werror -IInc \
  Src/hps/memory/hps_mem.c Src/hps/memory/hps_mempool.c Src/hps/sync/hps_sync.c \
  Src/hps/string/cstr.c Src/hps/iso8583/iso8583_engine.c Src/hps/tlv/ber_tlv.c \
  tests/hps/test_protocols.c -o "$tmp/test_protocols"
"$tmp/test_protocols"

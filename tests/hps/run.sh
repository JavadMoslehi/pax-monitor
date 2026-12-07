#!/bin/sh
set -eu
CC="${CC:-gcc}"
OUT="${OUT:-./test_sync_timer}"
SRC_SYNC="Src/pal/posix/pal_posix_sync.c"
LDFLAGS="-pthread"

case "$(uname -s 2>/dev/null || echo unknown)" in
  MINGW*|MSYS*|CYGWIN*)
    SRC_SYNC="Src/pal/win32/pal_win32_sync.c"
    LDFLAGS=""
    ;;
esac

"$CC" -std=c99 -pedantic -Wall -Wextra -Werror -O2 \
  -IInc \
  Src/hps/hps_mem.c \
  Src/hps/hps_sync.c \
  Src/hps/hps_mempool.c \
  Src/hps/hps_monotonic.c \
  Src/hps/hps_timeout.c \
  Src/hps/hps_timer.c \
  Src/hps/container/hash_map.c \
  Src/hps/container/hash_map_result.c \
  Src/hps/cache/cache.c \
  Src/hps/cache/cache_result.c \
  Src/hps/cache/memory_store.c \
  "$SRC_SYNC" \
  tests/hps/test_sync_timer.c \
  $LDFLAGS -o "$OUT"

"$OUT"

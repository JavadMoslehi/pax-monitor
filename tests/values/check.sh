#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cc=${CC:-gcc}
cxx=${CXX:-g++}
flags="${CFLAGS:-} -IInc -fcommon -ffunction-sections -fdata-sections -DRELEASE=1"
for source in \
    Src/hps/base/hps_object_text.c \
    Src/hps/net/hps_net.c \
    Src/hps/geometry/coordinate.c \
    Src/hps/geometry/size.c \
    Src/hps/time/hps_datetime.c \
    Src/hps/time/hps_interval_datetime.c \
    Src/hps/time/hps_timeout.c \
    Src/hps/time/hps_timer_snapshot.c \
    Src/hps/memory/hps_mempool_stats.c \
    Src/hps/net/hps_net_endpoint.c \
    Src/hps/ui/hps_input_spec.c \
    Src/hps/i18n/hps_i18n_language.c \
    Src/hps/iso8583/iso8583_bitmap.c \
    Src/hps/iso8583/iso8583_length.c \
    Src/hps/iso8583/iso8583_field_codec.c \
    Src/hps/iso8583/iso8583_field_def.c \
    Src/app/time/interval_date_time.c \
    Src/app/config/terminal_display_options.c \
    Src/app/config/terminal_receipts_options.c \
    Src/app/config/terminal_sales_options.c \
    Src/app/config/terminal_options.c \
    Src/app/config/terminal_configuration_server.c \
    Src/app/config/terminal_tms_server.c \
    Src/app/config/turning_ratings_setting.c \
    Src/app/config/business_setting.c \
    Src/hal/device/lcd_information.c \
    Src/hal/device/device.c \
    Src/hal/device/hal_timer.c \
    Src/hal/net/wl_status.c \
    Src/hal/net/net_endpoint.c \
    Src/pal/monitor/pal_terminal_capabilities.c \
    Src/pal/monitor/pal_model.c \
    Src/hps/iso8583/iso8583_mti.c \
    Src/hps/container/hps_str_view.c \
    Src/hps/container/hps_bytes_view.c \
    Src/app/time/date_time.c \
    Src/app/merchant/merchant.c \
    Src/hps/memory/hps_mem.c \
    Src/hps/string/cstr.c
do
    case "$source" in
      Src/hps/*) dialect=c89 ;;
      *) dialect=gnu99 ;;
    esac
    "$cc" -std="$dialect" $flags -c "$source" -o "$d/$(basename "$source").o"
done
for std in c89 iso9899:199409 c99 c11 c17 c23 c++98 c++11 c++17; do
    case "$std" in
        c++*) compiler=$cxx ;;
        *) compiler=$cc ;;
    esac
    "$compiler" -std="$std" $flags -pedantic-errors tests/values/test_values.c "$d"/*.o -Wl,--gc-sections -o "$d/test"
    "$d/test"
    echo "PASS $std: object lifecycle, formatting, types and accessors"
done

# A brace initializer can use runtime arguments in an automatic object from C99.
cat > "$d/runtime.c" <<'EOF'
#include "hps/geometry/size.h"
hps_size_t from_args(size_t w, size_t h)
{
    hps_size_t result = HPS_SIZE_INIT(w, h);
    return result;
}
EOF
"$cc" -std=c99 -IInc -pedantic-errors -fsyntax-only "$d/runtime.c"
if "$cc" -std=c89 -IInc -pedantic-errors -fsyntax-only "$d/runtime.c" 2>"$d/errors"; then
    echo "Expected C89 to reject runtime aggregate initializer elements" >&2
    exit 1
fi
echo "PASS C89/C99 runtime initializer distinction"

# A value call is never addressable. Compound literals are addressable in C99+.
cat > "$d/address.c" <<'END'
#include "hps/geometry/size.h"
size_t read_width(void)
{
    hps_size_t *p = &FACTORY(3u, 4u);
    return p->width;
}
END
"$cc" -IInc -std=c99 -pedantic-errors -DFACTORY=hps_size_make -fsyntax-only "$d/address.c"
for spec in c89:hps_size_make c89:hps_size_value c99:hps_size_value; do
    if "$cc" -IInc -std="${spec%:*}" -pedantic-errors -DFACTORY="${spec#*:}" \
        -fsyntax-only "$d/address.c" 2>"$d/errors"; then
        echo "Unexpected addressable function result in $spec" >&2
        exit 1
    fi
done
cat > "$d/types.c" <<'END'
typedef struct sdk_type_s { int field; } u32;
#define HPS_ENABLE_SHORT_TYPES 0
#include "hps/base/hps_base.h"
#include "hps/geometry/coordinate.h"
hps_u32 sdk_probe(u32 value) { return (hps_u32)value.field; }
END
"$cc" -IInc -std=c89 -pedantic-errors -fsyntax-only "$d/types.c"
echo 'PASS value vs compound literal and SDK alias opt-out'

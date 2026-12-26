#include <assert.h>
#include <string.h>
#include "hps/base/hps_types.h"
#include "hps/container/span.h"
#include "hps/container/map.h"
#include "hps/container/vector.h"

HPS_SPAN_DEFINE(int, sample_ro);
HPS_SPAN_MUT_DEFINE(int, sample_rw);
HPS_MAP_PAIR_DEFINE(int, int, sample_pair);
HPS_FIXED_MAP_DEFINE(int, int, 3, sample_fixed_map);
HPS_MAP_DEFINE(int, int, sample_map);
HPS_FIXED_VECTOR_DEFINE(int, 3, sample_fixed_vector);
HPS_VECTOR_DEFINE(int, sample_vector);

#include "hps/container/hps_range.h"

HPS_RANGE_DECLARE(test_int, int);
HPS_RANGE_IMPLEMENT(test_int, int)

#include "hps/geometry/coordinate.h"
#include "hps/geometry/size.h"
#include "hps/time/hps_datetime_type.h"
#include "hps/time/hps_interval_datetime.h"
#include "hps/time/hps_timeout.h"
#include "hps/time/hps_timer_snapshot.h"
#include "hps/memory/hps_mempool_stats.h"
#include "hps/net/hps_net_endpoint.h"
#include "hps/ui/hps_input_spec.h"
#include "hps/i18n/hps_i18n.h"
#include "hps/iso8583/iso8583_length.h"
#include "hps/iso8583/iso8583_field_codec.h"
#include "hps/iso8583/iso8583_field_def.h"
#include "app/time/interval_date_time.h"
#include "app/config/terminal_display_options.h"
#include "app/config/terminal_receipts_options.h"
#include "app/config/terminal_sales_options.h"
#include "app/config/terminal_options.h"
#include "app/config/terminal_configuration_server.h"
#include "app/config/terminal_tms_server.h"
#include "app/config/turning_ratings_setting.h"
#include "app/config/business_setting.h"
#include "hal/device/lcd_information.h"
#include "hal/device/device.h"
#include "hal/device/hal_timer.h"
#include "hal/net/mobile_link.h"
#include "hal/net/net_endpoint.h"
#include "pal/device/pal_terminal_capabilities.h"
#include "pal/device/pal_model.h"
#include "hps/iso8583/iso8583_mti.h"
#include "hps/container/hps_str_view.h"
#include "hps/container/hps_bytes_view.h"
#include "app/time/date_time.h"
#include "app/merchant/merchant.h"

static const char label[] = "host";
static bool test_policy(char c) { return c != 0; }


/* Exercise the same public contract through the typed API for each value. */
#define CHECK_OBJECT(type_, prefix_, sample_) do {                             \
    type_ a_, b_;                                                              \
    uint8_t text_[512];                                                        \
    assert(!prefix_##_is_valid(NULL));                                         \
    assert(!prefix_##_default(NULL));                                          \
    assert(prefix_##_default(&a_) == &a_ && prefix_##_is_default(&a_));         \
    assert(prefix_##_copy(&b_, &(sample_)) == &b_);                            \
    assert(!prefix_##_copy(&b_, NULL) && !prefix_##_move(NULL, &b_));          \
    assert(prefix_##_move(&b_, &b_) == &b_);                                   \
    assert(prefix_##_equals(&b_, &(sample_)));                                 \
    assert(prefix_##_move(&a_, &b_) == &a_ && prefix_##_is_default(&b_));      \
    prefix_##_swap(&a_, &b_);                                                  \
    assert(prefix_##_is_default(&a_) && prefix_##_equals(&b_, &(sample_)));    \
    assert(prefix_##_to_string(&b_, text_, sizeof(text_)) == text_);           \
    assert(text_[0] && !prefix_##_to_string(&b_, text_, 1u) && !text_[0]);     \
    prefix_##_clear(&b_);                                                      \
    assert(prefix_##_is_default(&b_));                                         \
} while (0)

static void check_object_api(void)
{
    usize w = 12u, h = 8u, out_w = 0u, out_h = 0u;
    hps_size_t (*factory)(usize, usize) = hps_size_value;
    hps_size_t a = factory(w++, h++);
    hps_size_t b = hps_size_make(12u, 8u);
    hps_coordinate_t pt = hps_coordinate_value(5u, 10u);
    hps_coordinate_t pt2 = hps_coordinate_value(5u, 11u);
    u32 x, y;
    u8 output[96];
    char small[2] = { 'x', 'y' };
    char text[96];
    const char str[] = "a\0b";
    const char similar[] = "a\0c";
    hps_str_view sv = hps_str_view_value(str, 3u);
    hps_str_view sv2 = hps_str_view_value(similar, 3u);
    hps_bytes_view bv = hps_bytes_view_value((const uint8_t *)str, 3u);
    iso8583_mti_t mti = iso8583_mti_value('0','2','0','0', ISO_FMT_ASCII);
    hps_datetime_t date = hps_datetime_value(2026u, 12u, 20u, 14u, 0u, 0u, 0u);
    hps_timeout_t timeout = hps_timeout_value((uint64_t)-1, 0u);
    pal_model_features_t model = pal_model_features_value(DEVICE_MODEL_S80_COLOR);
#if HPS_C_IS_C99
    hps_coordinate_t *literal = &hps_coordinate_make(9u, 2u);
    assert(literal->x == 9u && literal->y == 2u);
#endif
    assert(sizeof(u8) == 1 && sizeof(u16) == 2 && sizeof(u32) == 4 && sizeof(u64) == 8);
    assert(sizeof(i8) == 1 && sizeof(i16) == 2 && sizeof(i32) == 4 && sizeof(i64) == 8);
    assert(sizeof(isize) == sizeof(void *) && sizeof(usize) == sizeof(size_t));
    assert(sizeof(f32) == 4 && sizeof(f64) == 8);
#if HPS_HAS_INT128
    assert(sizeof(i128) == 16 && sizeof(u128) == 16);
#endif
    assert(w == 13u && h == 9u && model.color);
    assert(hps_size_is_valid(&a) && hps_size_equals(&a, &b));
    assert(hps_size_hash(&a) == hps_size_hash(&b));
    assert(hps_size_try_get(&a, &out_w, &out_h) && out_w == 12u && out_h == 8u);
    assert(!hps_size_try_get(&a, &w, NULL) && w == 13u);
    assert(hps_size_try_set(&b, 12u, 10u) && hps_size_compare(&a, &b) < 0);
    assert(hps_size_to_cstr(&a, text, sizeof(text)) == text);
    assert(strcmp(text, "size(width=12, height=8)") == 0);
    assert(hps_size_to_cstr(&a, text, strlen(text) + 1u) == text);
    assert(!hps_size_to_cstr(&a, text, strlen(text)) && !text[0]);
    assert(!hps_size_to_cstr(&a, small, 0u) && small[0] == 'x');
    assert(!hps_size_to_cstr(&a, small, 1u) && !small[0] && small[1] == 'y');
    assert(!hps_size_to_string(NULL, output, sizeof(output)) && !output[0]);
    assert(!hps_size_to_string(&a, NULL, 5u));
    assert(hps_size_reset(&b) == &b && hps_size_is_empty(&b));
    assert(hps_coordinate_compare(&pt, &pt2) < 0 && hps_coordinate_compare(&pt, NULL) > 0);
    assert(!hps_coordinate_try_get(&pt, &x, &x));
    assert(hps_coordinate_try_get(&pt, &x, &y) && x == 5u && y == 10u);
    assert(!hps_coordinate_try_set_x(NULL, 1u));
    assert(hps_coordinate_try_set_y(&pt, 11u) && hps_coordinate_try_get_y(&pt, &y));
    assert(y == 11u && hps_coordinate_hash(&pt) == hps_coordinate_hash(&pt2));
    assert(hps_coordinate_to_string(&pt, output, sizeof(output)) == output);
    assert(strcmp((char *)output, "coordinate(x=5, y=11)") == 0);
    assert(hps_timeout_to_string(&timeout, output, sizeof(output)) == output);
    assert(strstr((const char *)output, "18446744073709551615") != NULL);
    assert(!hps_str_view_equals(&sv, &sv2));
    assert(hps_datetime_is_valid(&date));
    date.month = 13u;
    assert(!hps_datetime_is_valid(&date));
    {
        iso8583_length_t len = iso8583_length_value(false, true, ISO_LEN_FIXED, ISO_LENGTH_ASCII);
        iso8583_field_codec_t codec = iso8583_field_codec_value(ISO_FMT_ASCII, ISO_CONTENT_N, ISO_PAD_NONE);
        iso8583_field_def_t def = iso8583_field_def_value(3u, 6u, 6u, len, codec, false, true);
        assert(iso8583_field_def_is_valid(&def));
        def.number = 65u;
        assert(!iso8583_field_def_is_valid(&def));
        len.fixed_width = false;
        assert(!iso8583_length_is_valid(&len));
        codec.content = ISO_CONTENT_B;
        assert(!iso8583_field_codec_is_valid(&codec));
    }
    assert(iso8583_mti_is_valid(&mti));
    mti.digits[2] = 'x';
    assert(!iso8583_mti_is_valid(&mti));
    CHECK_OBJECT(hps_str_view, hps_str_view, sv);
    CHECK_OBJECT(hps_bytes_view, hps_bytes_view, bv);
    CHECK_OBJECT(iso8583_mti_t, iso8583_mti, mti);
}

static void check_hps_coordinate(void)
{
    static const hps_coordinate_t initial = HPS_COORDINATE_INIT((uint32_t)1, (uint32_t)2);
    hps_coordinate_t obj = hps_coordinate_make((uint32_t)1, (uint32_t)2);
    hps_coordinate_t by_function = (hps_coordinate_make)((uint32_t)1, (uint32_t)2);
    hps_coordinate_t by_value = hps_coordinate_value((uint32_t)1, (uint32_t)2);
    hps_coordinate_t dest;
    assert(hps_coordinate_equals(&by_value, &initial));
    CHECK_OBJECT(hps_coordinate_t, hps_coordinate, initial);
    assert(hps_coordinate_init(NULL, initial.x, initial.y) == NULL);
    assert(hps_coordinate_init(&dest, initial.x, initial.y) == &dest);
    assert(dest.x == initial.x);
    assert(dest.y == initial.y);
    assert(obj.x == initial.x);
    assert(by_function.x == initial.x);
    hps_coordinate_set_x(&obj, (uint32_t)2);
    assert(hps_coordinate_get_x(&obj) == (uint32_t)2);
    hps_coordinate_set_x(NULL, initial.x);
    assert(hps_coordinate_get_x(NULL) == 0);
    assert(obj.y == initial.y);
    assert(by_function.y == initial.y);
    hps_coordinate_set_y(&obj, (uint32_t)3);
    assert(hps_coordinate_get_y(&obj) == (uint32_t)3);
    hps_coordinate_set_y(NULL, initial.y);
    assert(hps_coordinate_get_y(NULL) == 0);
}

static void check_hps_size(void)
{
    static const hps_size_t initial = HPS_SIZE_INIT((size_t)1, (size_t)2);
    hps_size_t obj = hps_size_make((size_t)1, (size_t)2);
    hps_size_t by_function = (hps_size_make)((size_t)1, (size_t)2);
    hps_size_t by_value = hps_size_value((size_t)1, (size_t)2);
    hps_size_t dest;
    assert(hps_size_equals(&by_value, &initial));
    CHECK_OBJECT(hps_size_t, hps_size, initial);
    assert(hps_size_init(NULL, initial.width, initial.height) == NULL);
    assert(hps_size_init(&dest, initial.width, initial.height) == &dest);
    assert(dest.width == initial.width);
    assert(dest.height == initial.height);
    assert(obj.width == initial.width);
    assert(by_function.width == initial.width);
    hps_size_set_width(&obj, (size_t)2);
    assert(hps_size_get_width(&obj) == (size_t)2);
    hps_size_set_width(NULL, initial.width);
    assert(hps_size_get_width(NULL) == 0);
    assert(obj.height == initial.height);
    assert(by_function.height == initial.height);
    hps_size_set_height(&obj, (size_t)3);
    assert(hps_size_get_height(&obj) == (size_t)3);
    hps_size_set_height(NULL, initial.height);
    assert(hps_size_get_height(NULL) == 0);
}

static void check_hps_datetime(void)
{
    static const hps_datetime_t initial = HPS_DATETIME_INIT((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7);
    hps_datetime_t obj = hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7);
    hps_datetime_t by_function = (hps_datetime_make)((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7);
    hps_datetime_t by_value = hps_datetime_value((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7);
    hps_datetime_t dest;
    assert(hps_datetime_equals(&by_value, &initial));
    CHECK_OBJECT(hps_datetime_t, hps_datetime, initial);
    assert(hps_datetime_init(NULL, initial.year, initial.month, initial.day, initial.hour, initial.minute, initial.second, initial.weekday) == NULL);
    assert(hps_datetime_init(&dest, initial.year, initial.month, initial.day, initial.hour, initial.minute, initial.second, initial.weekday) == &dest);
    assert(dest.year == initial.year);
    assert(dest.month == initial.month);
    assert(dest.day == initial.day);
    assert(dest.hour == initial.hour);
    assert(dest.minute == initial.minute);
    assert(dest.second == initial.second);
    assert(dest.weekday == initial.weekday);
    assert(obj.year == initial.year);
    assert(by_function.year == initial.year);
    hps_datetime_set_year(&obj, (uint16_t)2);
    assert(hps_datetime_get_year(&obj) == (uint16_t)2);
    hps_datetime_set_year(NULL, initial.year);
    assert(hps_datetime_get_year(NULL) == 0);
    assert(obj.month == initial.month);
    assert(by_function.month == initial.month);
    hps_datetime_set_month(&obj, (uint8_t)3);
    assert(hps_datetime_get_month(&obj) == (uint8_t)3);
    hps_datetime_set_month(NULL, initial.month);
    assert(hps_datetime_get_month(NULL) == 0);
    assert(obj.day == initial.day);
    assert(by_function.day == initial.day);
    hps_datetime_set_day(&obj, (uint8_t)4);
    assert(hps_datetime_get_day(&obj) == (uint8_t)4);
    hps_datetime_set_day(NULL, initial.day);
    assert(hps_datetime_get_day(NULL) == 0);
    assert(obj.hour == initial.hour);
    assert(by_function.hour == initial.hour);
    hps_datetime_set_hour(&obj, (uint8_t)5);
    assert(hps_datetime_get_hour(&obj) == (uint8_t)5);
    hps_datetime_set_hour(NULL, initial.hour);
    assert(hps_datetime_get_hour(NULL) == 0);
    assert(obj.minute == initial.minute);
    assert(by_function.minute == initial.minute);
    hps_datetime_set_minute(&obj, (uint8_t)6);
    assert(hps_datetime_get_minute(&obj) == (uint8_t)6);
    hps_datetime_set_minute(NULL, initial.minute);
    assert(hps_datetime_get_minute(NULL) == 0);
    assert(obj.second == initial.second);
    assert(by_function.second == initial.second);
    hps_datetime_set_second(&obj, (uint8_t)7);
    assert(hps_datetime_get_second(&obj) == (uint8_t)7);
    hps_datetime_set_second(NULL, initial.second);
    assert(hps_datetime_get_second(NULL) == 0);
    assert(obj.weekday == initial.weekday);
    assert(by_function.weekday == initial.weekday);
    hps_datetime_set_weekday(&obj, (uint8_t)8);
    assert(hps_datetime_get_weekday(&obj) == (uint8_t)8);
    hps_datetime_set_weekday(NULL, initial.weekday);
    assert(hps_datetime_get_weekday(NULL) == 0);
}

static void check_hps_interval_datetime(void)
{
    static const hps_interval_datetime_t initial = HPS_INTERVAL_DATETIME_INIT(HPS_DATETIME_INIT((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), HPS_DATETIME_INIT((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    hps_interval_datetime_t obj = hps_interval_datetime_make(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    hps_interval_datetime_t by_function = (hps_interval_datetime_make)(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    hps_interval_datetime_t by_value = hps_interval_datetime_value(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    hps_interval_datetime_t dest;
    assert(hps_interval_datetime_equals(&by_value, &initial));
    CHECK_OBJECT(hps_interval_datetime_t, hps_interval_datetime, initial);
    assert(hps_interval_datetime_init(NULL, initial.start, initial.end) == NULL);
    assert(hps_interval_datetime_init(&dest, initial.start, initial.end) == &dest);
    assert(dest.start.year == initial.start.year);
    assert(dest.end.year == initial.end.year);
    assert(obj.start.year == initial.start.year);
    assert(by_function.start.year == initial.start.year);
    hps_interval_datetime_set_start(&obj, hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    assert(hps_interval_datetime_get_start(&obj).year == hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8).year);
    hps_interval_datetime_set_start(NULL, initial.start);
    assert(hps_interval_datetime_get_start(NULL).year == 0);
    assert(obj.end.year == initial.end.year);
    assert(by_function.end.year == initial.end.year);
    hps_interval_datetime_set_end(&obj, hps_datetime_make((uint16_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8, (uint8_t)9));
    assert(hps_interval_datetime_get_end(&obj).year == hps_datetime_make((uint16_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8, (uint8_t)9).year);
    hps_interval_datetime_set_end(NULL, initial.end);
    assert(hps_interval_datetime_get_end(NULL).year == 0);
}

static void check_hps_timeout(void)
{
    static const hps_timeout_t initial = HPS_TIMEOUT_INIT((uint64_t)1, (uint64_t)2);
    hps_timeout_t obj = hps_timeout_make((uint64_t)1, (uint64_t)2);
    hps_timeout_t by_function = (hps_timeout_make)((uint64_t)1, (uint64_t)2);
    hps_timeout_t by_value = hps_timeout_value((uint64_t)1, (uint64_t)2);
    hps_timeout_t dest;
    assert(hps_timeout_equals(&by_value, &initial));
    CHECK_OBJECT(hps_timeout_t, hps_timeout, initial);
    assert(hps_timeout_init(NULL, initial.started_ms, initial.duration_ms) == NULL);
    assert(hps_timeout_init(&dest, initial.started_ms, initial.duration_ms) == &dest);
    assert(dest.started_ms == initial.started_ms);
    assert(dest.duration_ms == initial.duration_ms);
    assert(obj.started_ms == initial.started_ms);
    assert(by_function.started_ms == initial.started_ms);
    hps_timeout_set_started_ms(&obj, (uint64_t)2);
    assert(hps_timeout_get_started_ms(&obj) == (uint64_t)2);
    hps_timeout_set_started_ms(NULL, initial.started_ms);
    assert(hps_timeout_get_started_ms(NULL) == 0);
    assert(obj.duration_ms == initial.duration_ms);
    assert(by_function.duration_ms == initial.duration_ms);
    hps_timeout_set_duration_ms(&obj, (uint64_t)3);
    assert(hps_timeout_get_duration_ms(&obj) == (uint64_t)3);
    hps_timeout_set_duration_ms(NULL, initial.duration_ms);
    assert(hps_timeout_get_duration_ms(NULL) == 0);
}

static void check_hps_timer_snapshot(void)
{
    static const hps_timer_snapshot_t initial = HPS_TIMER_SNAPSHOT_INIT((uint64_t)1, (uint64_t)2, (uint64_t)3, (hps_timer_state_t)1, false);
    hps_timer_snapshot_t obj = hps_timer_snapshot_make((uint64_t)1, (uint64_t)2, (uint64_t)3, (hps_timer_state_t)1, false);
    hps_timer_snapshot_t by_function = (hps_timer_snapshot_make)((uint64_t)1, (uint64_t)2, (uint64_t)3, (hps_timer_state_t)1, false);
    hps_timer_snapshot_t by_value = hps_timer_snapshot_value((uint64_t)1, (uint64_t)2, (uint64_t)3, (hps_timer_state_t)1, false);
    hps_timer_snapshot_t dest;
    assert(hps_timer_snapshot_equals(&by_value, &initial));
    CHECK_OBJECT(hps_timer_snapshot_t, hps_timer_snapshot, initial);
    assert(hps_timer_snapshot_init(NULL, initial.duration_ms, initial.elapsed_ms, initial.remaining_ms, initial.state, initial.expired) == NULL);
    assert(hps_timer_snapshot_init(&dest, initial.duration_ms, initial.elapsed_ms, initial.remaining_ms, initial.state, initial.expired) == &dest);
    assert(dest.duration_ms == initial.duration_ms);
    assert(dest.elapsed_ms == initial.elapsed_ms);
    assert(dest.remaining_ms == initial.remaining_ms);
    assert(dest.state == initial.state);
    assert(dest.expired == initial.expired);
    assert(obj.duration_ms == initial.duration_ms);
    assert(by_function.duration_ms == initial.duration_ms);
    hps_timer_snapshot_set_duration_ms(&obj, (uint64_t)2);
    assert(hps_timer_snapshot_get_duration_ms(&obj) == (uint64_t)2);
    hps_timer_snapshot_set_duration_ms(NULL, initial.duration_ms);
    assert(hps_timer_snapshot_get_duration_ms(NULL) == 0);
    assert(obj.elapsed_ms == initial.elapsed_ms);
    assert(by_function.elapsed_ms == initial.elapsed_ms);
    hps_timer_snapshot_set_elapsed_ms(&obj, (uint64_t)3);
    assert(hps_timer_snapshot_get_elapsed_ms(&obj) == (uint64_t)3);
    hps_timer_snapshot_set_elapsed_ms(NULL, initial.elapsed_ms);
    assert(hps_timer_snapshot_get_elapsed_ms(NULL) == 0);
    assert(obj.remaining_ms == initial.remaining_ms);
    assert(by_function.remaining_ms == initial.remaining_ms);
    hps_timer_snapshot_set_remaining_ms(&obj, (uint64_t)4);
    assert(hps_timer_snapshot_get_remaining_ms(&obj) == (uint64_t)4);
    hps_timer_snapshot_set_remaining_ms(NULL, initial.remaining_ms);
    assert(hps_timer_snapshot_get_remaining_ms(NULL) == 0);
    assert(obj.state == initial.state);
    assert(by_function.state == initial.state);
    hps_timer_snapshot_set_state(&obj, (hps_timer_state_t)0);
    assert(hps_timer_snapshot_get_state(&obj) == (hps_timer_state_t)0);
    hps_timer_snapshot_set_state(NULL, initial.state);
    assert(hps_timer_snapshot_get_state(NULL) == 0);
    assert(obj.expired == initial.expired);
    assert(by_function.expired == initial.expired);
    hps_timer_snapshot_set_expired(&obj, true);
    assert(hps_timer_snapshot_get_expired(&obj) == true);
    hps_timer_snapshot_set_expired(NULL, initial.expired);
    assert(hps_timer_snapshot_get_expired(NULL) == 0);
}

static void check_hps_mempool_stats(void)
{
    static const hps_mempool_stats initial = HPS_MEMPOOL_STATS_INIT((size_t)1, (size_t)2, (size_t)3, (size_t)4);
    hps_mempool_stats obj = hps_mempool_stats_make((size_t)1, (size_t)2, (size_t)3, (size_t)4);
    hps_mempool_stats by_function = (hps_mempool_stats_make)((size_t)1, (size_t)2, (size_t)3, (size_t)4);
    hps_mempool_stats by_value = hps_mempool_stats_value((size_t)1, (size_t)2, (size_t)3, (size_t)4);
    hps_mempool_stats dest;
    assert(hps_mempool_stats_equals(&by_value, &initial));
    CHECK_OBJECT(hps_mempool_stats, hps_mempool_stats, initial);
    assert(hps_mempool_stats_init(NULL, initial.capacity, initial.used, initial.peak_used, initial.free_count) == NULL);
    assert(hps_mempool_stats_init(&dest, initial.capacity, initial.used, initial.peak_used, initial.free_count) == &dest);
    assert(dest.capacity == initial.capacity);
    assert(dest.used == initial.used);
    assert(dest.peak_used == initial.peak_used);
    assert(dest.free_count == initial.free_count);
    assert(obj.capacity == initial.capacity);
    assert(by_function.capacity == initial.capacity);
    hps_mempool_stats_set_capacity(&obj, (size_t)2);
    assert(hps_mempool_stats_get_capacity(&obj) == (size_t)2);
    hps_mempool_stats_set_capacity(NULL, initial.capacity);
    assert(hps_mempool_stats_get_capacity(NULL) == 0);
    assert(obj.used == initial.used);
    assert(by_function.used == initial.used);
    hps_mempool_stats_set_used(&obj, (size_t)3);
    assert(hps_mempool_stats_get_used(&obj) == (size_t)3);
    hps_mempool_stats_set_used(NULL, initial.used);
    assert(hps_mempool_stats_get_used(NULL) == 0);
    assert(obj.peak_used == initial.peak_used);
    assert(by_function.peak_used == initial.peak_used);
    hps_mempool_stats_set_peak_used(&obj, (size_t)4);
    assert(hps_mempool_stats_get_peak_used(&obj) == (size_t)4);
    hps_mempool_stats_set_peak_used(NULL, initial.peak_used);
    assert(hps_mempool_stats_get_peak_used(NULL) == 0);
    assert(obj.free_count == initial.free_count);
    assert(by_function.free_count == initial.free_count);
    hps_mempool_stats_set_free_count(&obj, (size_t)5);
    assert(hps_mempool_stats_get_free_count(&obj) == (size_t)5);
    hps_mempool_stats_set_free_count(NULL, initial.free_count);
    assert(hps_mempool_stats_get_free_count(NULL) == 0);
}

static void check_hps_net_endpoint(void)
{
    static const hps_net_endpoint_t initial = HPS_NET_ENDPOINT_INIT(label, (uint16_t)2, (hps_net_proto_t)0, (hps_net_media_t)1, (uint32_t)5, (uint32_t)6, (uint32_t)7);
    hps_net_endpoint_t obj = hps_net_endpoint_make(label, (uint16_t)2, (hps_net_proto_t)0, (hps_net_media_t)1, (uint32_t)5, (uint32_t)6, (uint32_t)7);
    hps_net_endpoint_t by_function = (hps_net_endpoint_make)(label, (uint16_t)2, (hps_net_proto_t)0, (hps_net_media_t)1, (uint32_t)5, (uint32_t)6, (uint32_t)7);
    hps_net_endpoint_t by_value = hps_net_endpoint_value(label, (uint16_t)2, (hps_net_proto_t)0, (hps_net_media_t)1, (uint32_t)5, (uint32_t)6, (uint32_t)7);
    hps_net_endpoint_t dest;
    assert(hps_net_endpoint_equals(&by_value, &initial));
    CHECK_OBJECT(hps_net_endpoint_t, hps_net_endpoint, initial);
    assert(hps_net_endpoint_init(NULL, initial.host, initial.port, initial.proto, initial.media, initial.connect_timeout_ms, initial.io_timeout_ms, initial.flags) == NULL);
    assert(hps_net_endpoint_init(&dest, initial.host, initial.port, initial.proto, initial.media, initial.connect_timeout_ms, initial.io_timeout_ms, initial.flags) == &dest);
    assert(dest.host == initial.host);
    assert(dest.port == initial.port);
    assert(dest.proto == initial.proto);
    assert(dest.media == initial.media);
    assert(dest.connect_timeout_ms == initial.connect_timeout_ms);
    assert(dest.io_timeout_ms == initial.io_timeout_ms);
    assert(dest.flags == initial.flags);
    assert(obj.host == initial.host);
    assert(by_function.host == initial.host);
    hps_net_endpoint_set_host(&obj, label);
    assert(hps_net_endpoint_get_host(&obj) == label);
    hps_net_endpoint_set_host(NULL, initial.host);
    assert(hps_net_endpoint_get_host(NULL) == 0);
    assert(obj.port == initial.port);
    assert(by_function.port == initial.port);
    hps_net_endpoint_set_port(&obj, (uint16_t)3);
    assert(hps_net_endpoint_get_port(&obj) == (uint16_t)3);
    hps_net_endpoint_set_port(NULL, initial.port);
    assert(hps_net_endpoint_get_port(NULL) == 0);
    assert(obj.proto == initial.proto);
    assert(by_function.proto == initial.proto);
    hps_net_endpoint_set_proto(&obj, (hps_net_proto_t)1);
    assert(hps_net_endpoint_get_proto(&obj) == (hps_net_proto_t)1);
    hps_net_endpoint_set_proto(NULL, initial.proto);
    assert(hps_net_endpoint_get_proto(NULL) == 0);
    assert(obj.media == initial.media);
    assert(by_function.media == initial.media);
    hps_net_endpoint_set_media(&obj, (hps_net_media_t)0);
    assert(hps_net_endpoint_get_media(&obj) == (hps_net_media_t)0);
    hps_net_endpoint_set_media(NULL, initial.media);
    assert(hps_net_endpoint_get_media(NULL) == 0);
    assert(obj.connect_timeout_ms == initial.connect_timeout_ms);
    assert(by_function.connect_timeout_ms == initial.connect_timeout_ms);
    hps_net_endpoint_set_connect_timeout_ms(&obj, (uint32_t)6);
    assert(hps_net_endpoint_get_connect_timeout_ms(&obj) == (uint32_t)6);
    hps_net_endpoint_set_connect_timeout_ms(NULL, initial.connect_timeout_ms);
    assert(hps_net_endpoint_get_connect_timeout_ms(NULL) == 0);
    assert(obj.io_timeout_ms == initial.io_timeout_ms);
    assert(by_function.io_timeout_ms == initial.io_timeout_ms);
    hps_net_endpoint_set_io_timeout_ms(&obj, (uint32_t)7);
    assert(hps_net_endpoint_get_io_timeout_ms(&obj) == (uint32_t)7);
    hps_net_endpoint_set_io_timeout_ms(NULL, initial.io_timeout_ms);
    assert(hps_net_endpoint_get_io_timeout_ms(NULL) == 0);
    assert(obj.flags == initial.flags);
    assert(by_function.flags == initial.flags);
    hps_net_endpoint_set_flags(&obj, (uint32_t)8);
    assert(hps_net_endpoint_get_flags(&obj) == (uint32_t)8);
    hps_net_endpoint_set_flags(NULL, initial.flags);
    assert(hps_net_endpoint_get_flags(NULL) == 0);
}

static void check_hps_input_spec(void)
{
    static const hps_input_spec_t initial = HPS_INPUT_SPEC_INIT((hps_input_mode_t)0, (size_t)2, (size_t)3, (int32_t)4, (uint32_t)5, true, false, true, false, (char)10, test_policy);
    hps_input_spec_t obj = hps_input_spec_make((hps_input_mode_t)0, (size_t)2, (size_t)3, (int32_t)4, (uint32_t)5, true, false, true, false, (char)10, test_policy);
    hps_input_spec_t by_function = (hps_input_spec_make)((hps_input_mode_t)0, (size_t)2, (size_t)3, (int32_t)4, (uint32_t)5, true, false, true, false, (char)10, test_policy);
    hps_input_spec_t by_value = hps_input_spec_value((hps_input_mode_t)0, (size_t)2, (size_t)3, (int32_t)4, (uint32_t)5, true, false, true, false, (char)10, test_policy);
    hps_input_spec_t dest;
    assert(hps_input_spec_equals(&by_value, &initial));
    CHECK_OBJECT(hps_input_spec_t, hps_input_spec, initial);
    assert(hps_input_spec_init(NULL, initial.mode, initial.min_len, initial.max_len, initial.line, initial.timeout_ms, initial.allow_leading_zero, initial.group_thousands, initial.auto_dot_3, initial.uppercase, initial.mask_char, initial.char_policy) == NULL);
    assert(hps_input_spec_init(&dest, initial.mode, initial.min_len, initial.max_len, initial.line, initial.timeout_ms, initial.allow_leading_zero, initial.group_thousands, initial.auto_dot_3, initial.uppercase, initial.mask_char, initial.char_policy) == &dest);
    assert(dest.mode == initial.mode);
    assert(dest.min_len == initial.min_len);
    assert(dest.max_len == initial.max_len);
    assert(dest.line == initial.line);
    assert(dest.timeout_ms == initial.timeout_ms);
    assert(dest.allow_leading_zero == initial.allow_leading_zero);
    assert(dest.group_thousands == initial.group_thousands);
    assert(dest.auto_dot_3 == initial.auto_dot_3);
    assert(dest.uppercase == initial.uppercase);
    assert(dest.mask_char == initial.mask_char);
    assert(dest.char_policy == initial.char_policy);
    assert(obj.mode == initial.mode);
    assert(by_function.mode == initial.mode);
    hps_input_spec_set_mode(&obj, (hps_input_mode_t)1);
    assert(hps_input_spec_get_mode(&obj) == (hps_input_mode_t)1);
    hps_input_spec_set_mode(NULL, initial.mode);
    assert(hps_input_spec_get_mode(NULL) == 0);
    assert(obj.min_len == initial.min_len);
    assert(by_function.min_len == initial.min_len);
    hps_input_spec_set_min_len(&obj, (size_t)3);
    assert(hps_input_spec_get_min_len(&obj) == (size_t)3);
    hps_input_spec_set_min_len(NULL, initial.min_len);
    assert(hps_input_spec_get_min_len(NULL) == 0);
    assert(obj.max_len == initial.max_len);
    assert(by_function.max_len == initial.max_len);
    hps_input_spec_set_max_len(&obj, (size_t)4);
    assert(hps_input_spec_get_max_len(&obj) == (size_t)4);
    hps_input_spec_set_max_len(NULL, initial.max_len);
    assert(hps_input_spec_get_max_len(NULL) == 0);
    assert(obj.line == initial.line);
    assert(by_function.line == initial.line);
    hps_input_spec_set_line(&obj, (int32_t)5);
    assert(hps_input_spec_get_line(&obj) == (int32_t)5);
    hps_input_spec_set_line(NULL, initial.line);
    assert(hps_input_spec_get_line(NULL) == 0);
    assert(obj.timeout_ms == initial.timeout_ms);
    assert(by_function.timeout_ms == initial.timeout_ms);
    hps_input_spec_set_timeout_ms(&obj, (uint32_t)6);
    assert(hps_input_spec_get_timeout_ms(&obj) == (uint32_t)6);
    hps_input_spec_set_timeout_ms(NULL, initial.timeout_ms);
    assert(hps_input_spec_get_timeout_ms(NULL) == 0);
    assert(obj.allow_leading_zero == initial.allow_leading_zero);
    assert(by_function.allow_leading_zero == initial.allow_leading_zero);
    hps_input_spec_set_allow_leading_zero(&obj, false);
    assert(hps_input_spec_get_allow_leading_zero(&obj) == false);
    hps_input_spec_set_allow_leading_zero(NULL, initial.allow_leading_zero);
    assert(hps_input_spec_get_allow_leading_zero(NULL) == 0);
    assert(obj.group_thousands == initial.group_thousands);
    assert(by_function.group_thousands == initial.group_thousands);
    hps_input_spec_set_group_thousands(&obj, true);
    assert(hps_input_spec_get_group_thousands(&obj) == true);
    hps_input_spec_set_group_thousands(NULL, initial.group_thousands);
    assert(hps_input_spec_get_group_thousands(NULL) == 0);
    assert(obj.auto_dot_3 == initial.auto_dot_3);
    assert(by_function.auto_dot_3 == initial.auto_dot_3);
    hps_input_spec_set_auto_dot_3(&obj, false);
    assert(hps_input_spec_get_auto_dot_3(&obj) == false);
    hps_input_spec_set_auto_dot_3(NULL, initial.auto_dot_3);
    assert(hps_input_spec_get_auto_dot_3(NULL) == 0);
    assert(obj.uppercase == initial.uppercase);
    assert(by_function.uppercase == initial.uppercase);
    hps_input_spec_set_uppercase(&obj, true);
    assert(hps_input_spec_get_uppercase(&obj) == true);
    hps_input_spec_set_uppercase(NULL, initial.uppercase);
    assert(hps_input_spec_get_uppercase(NULL) == 0);
    assert(obj.mask_char == initial.mask_char);
    assert(by_function.mask_char == initial.mask_char);
    hps_input_spec_set_mask_char(&obj, (char)11);
    assert(hps_input_spec_get_mask_char(&obj) == (char)11);
    hps_input_spec_set_mask_char(NULL, initial.mask_char);
    assert(hps_input_spec_get_mask_char(NULL) == 0);
    assert(obj.char_policy == initial.char_policy);
    assert(by_function.char_policy == initial.char_policy);
    hps_input_spec_set_char_policy(&obj, test_policy);
    assert(hps_input_spec_get_char_policy(&obj) == test_policy);
    hps_input_spec_set_char_policy(NULL, initial.char_policy);
    assert(hps_input_spec_get_char_policy(NULL) == 0);
}

static void check_hps_i18n_language(void)
{
    static const hps_i18n_language_t initial = HPS_I18N_LANGUAGE_INIT(label, label, (hps_i18n_direction_t)0);
    hps_i18n_language_t obj = hps_i18n_language_make(label, label, (hps_i18n_direction_t)0);
    hps_i18n_language_t by_function = (hps_i18n_language_make)(label, label, (hps_i18n_direction_t)0);
    hps_i18n_language_t by_value = hps_i18n_language_value(label, label, (hps_i18n_direction_t)0);
    hps_i18n_language_t dest;
    assert(hps_i18n_language_equals(&by_value, &initial));
    CHECK_OBJECT(hps_i18n_language_t, hps_i18n_language, initial);
    assert(hps_i18n_language_init(NULL, initial.code, initial.native_name, initial.direction) == NULL);
    assert(hps_i18n_language_init(&dest, initial.code, initial.native_name, initial.direction) == &dest);
    assert(dest.code == initial.code);
    assert(dest.native_name == initial.native_name);
    assert(dest.direction == initial.direction);
    assert(obj.code == initial.code);
    assert(by_function.code == initial.code);
    hps_i18n_language_set_code(&obj, label);
    assert(hps_i18n_language_get_code(&obj) == label);
    hps_i18n_language_set_code(NULL, initial.code);
    assert(hps_i18n_language_get_code(NULL) == 0);
    assert(obj.native_name == initial.native_name);
    assert(by_function.native_name == initial.native_name);
    hps_i18n_language_set_native_name(&obj, label);
    assert(hps_i18n_language_get_native_name(&obj) == label);
    hps_i18n_language_set_native_name(NULL, initial.native_name);
    assert(hps_i18n_language_get_native_name(NULL) == 0);
    assert(obj.direction == initial.direction);
    assert(by_function.direction == initial.direction);
    hps_i18n_language_set_direction(&obj, (hps_i18n_direction_t)1);
    assert(hps_i18n_language_get_direction(&obj) == (hps_i18n_direction_t)1);
    hps_i18n_language_set_direction(NULL, initial.direction);
    assert(hps_i18n_language_get_direction(NULL) == 0);
}

static void check_iso8583_length(void)
{
    static const iso8583_length_t initial = ISO8583_LENGTH_INIT(false, true, (iso8583_len_type_t)0, (iso8583_length_encoding_t)1);
    iso8583_length_t obj = iso8583_length_make(false, true, (iso8583_len_type_t)0, (iso8583_length_encoding_t)1);
    iso8583_length_t by_function = (iso8583_length_make)(false, true, (iso8583_len_type_t)0, (iso8583_length_encoding_t)1);
    iso8583_length_t by_value = iso8583_length_value(false, true, (iso8583_len_type_t)0, (iso8583_length_encoding_t)1);
    iso8583_length_t dest;
    assert(iso8583_length_equals(&by_value, &initial));
    CHECK_OBJECT(iso8583_length_t, iso8583_length, initial);
    assert(iso8583_length_init(NULL, initial.has_prefix, initial.fixed_width, initial.type, initial.encoding) == NULL);
    assert(iso8583_length_init(&dest, initial.has_prefix, initial.fixed_width, initial.type, initial.encoding) == &dest);
    assert(dest.has_prefix == initial.has_prefix);
    assert(dest.fixed_width == initial.fixed_width);
    assert(dest.type == initial.type);
    assert(dest.encoding == initial.encoding);
    assert(obj.has_prefix == initial.has_prefix);
    assert(by_function.has_prefix == initial.has_prefix);
    iso8583_length_set_has_prefix(&obj, true);
    assert(iso8583_length_get_has_prefix(&obj) == true);
    iso8583_length_set_has_prefix(NULL, initial.has_prefix);
    assert(iso8583_length_get_has_prefix(NULL) == 0);
    assert(obj.fixed_width == initial.fixed_width);
    assert(by_function.fixed_width == initial.fixed_width);
    iso8583_length_set_fixed_width(&obj, false);
    assert(iso8583_length_get_fixed_width(&obj) == false);
    iso8583_length_set_fixed_width(NULL, initial.fixed_width);
    assert(iso8583_length_get_fixed_width(NULL) == 0);
    assert(obj.type == initial.type);
    assert(by_function.type == initial.type);
    iso8583_length_set_type(&obj, (iso8583_len_type_t)1);
    assert(iso8583_length_get_type(&obj) == (iso8583_len_type_t)1);
    iso8583_length_set_type(NULL, initial.type);
    assert(iso8583_length_get_type(NULL) == 0);
    assert(obj.encoding == initial.encoding);
    assert(by_function.encoding == initial.encoding);
    iso8583_length_set_encoding(&obj, (iso8583_length_encoding_t)0);
    assert(iso8583_length_get_encoding(&obj) == (iso8583_length_encoding_t)0);
    iso8583_length_set_encoding(NULL, initial.encoding);
    assert(iso8583_length_get_encoding(NULL) == 0);
}

static void check_iso8583_field_codec(void)
{
    static const iso8583_field_codec_t initial = ISO8583_FIELD_CODEC_INIT((iso8583_format_t)0, (iso8583_field_content_t)1, (iso8583_pad_t)0);
    iso8583_field_codec_t obj = iso8583_field_codec_make((iso8583_format_t)0, (iso8583_field_content_t)1, (iso8583_pad_t)0);
    iso8583_field_codec_t by_function = (iso8583_field_codec_make)((iso8583_format_t)0, (iso8583_field_content_t)1, (iso8583_pad_t)0);
    iso8583_field_codec_t by_value = iso8583_field_codec_value((iso8583_format_t)0, (iso8583_field_content_t)1, (iso8583_pad_t)0);
    iso8583_field_codec_t dest;
    assert(iso8583_field_codec_equals(&by_value, &initial));
    CHECK_OBJECT(iso8583_field_codec_t, iso8583_field_codec, initial);
    assert(iso8583_field_codec_init(NULL, initial.encoding, initial.content, initial.padding) == NULL);
    assert(iso8583_field_codec_init(&dest, initial.encoding, initial.content, initial.padding) == &dest);
    assert(dest.encoding == initial.encoding);
    assert(dest.content == initial.content);
    assert(dest.padding == initial.padding);
    assert(obj.encoding == initial.encoding);
    assert(by_function.encoding == initial.encoding);
    iso8583_field_codec_set_encoding(&obj, (iso8583_format_t)1);
    assert(iso8583_field_codec_get_encoding(&obj) == (iso8583_format_t)1);
    iso8583_field_codec_set_encoding(NULL, initial.encoding);
    assert(iso8583_field_codec_get_encoding(NULL) == 0);
    assert(obj.content == initial.content);
    assert(by_function.content == initial.content);
    iso8583_field_codec_set_content(&obj, (iso8583_field_content_t)0);
    assert(iso8583_field_codec_get_content(&obj) == (iso8583_field_content_t)0);
    iso8583_field_codec_set_content(NULL, initial.content);
    assert(iso8583_field_codec_get_content(NULL) == 0);
    assert(obj.padding == initial.padding);
    assert(by_function.padding == initial.padding);
    iso8583_field_codec_set_padding(&obj, (iso8583_pad_t)1);
    assert(iso8583_field_codec_get_padding(&obj) == (iso8583_pad_t)1);
    iso8583_field_codec_set_padding(NULL, initial.padding);
    assert(iso8583_field_codec_get_padding(NULL) == 0);
}

static void check_iso8583_field_def(void)
{
    static const iso8583_field_def_t initial = ISO8583_FIELD_DEF_INIT((uint16_t)1, (uint16_t)2, (uint16_t)3, ISO8583_LENGTH_INIT(true, false, (iso8583_len_type_t)1, (iso8583_length_encoding_t)0), ISO8583_FIELD_CODEC_INIT((iso8583_format_t)0, (iso8583_field_content_t)1, (iso8583_pad_t)0), true, false);
    iso8583_field_def_t obj = iso8583_field_def_make((uint16_t)1, (uint16_t)2, (uint16_t)3, iso8583_length_make(true, false, (iso8583_len_type_t)1, (iso8583_length_encoding_t)0), iso8583_field_codec_make((iso8583_format_t)0, (iso8583_field_content_t)1, (iso8583_pad_t)0), true, false);
    iso8583_field_def_t by_function = (iso8583_field_def_make)((uint16_t)1, (uint16_t)2, (uint16_t)3, iso8583_length_make(true, false, (iso8583_len_type_t)1, (iso8583_length_encoding_t)0), iso8583_field_codec_make((iso8583_format_t)0, (iso8583_field_content_t)1, (iso8583_pad_t)0), true, false);
    iso8583_field_def_t by_value = iso8583_field_def_value((uint16_t)1, (uint16_t)2, (uint16_t)3, iso8583_length_make(true, false, (iso8583_len_type_t)1, (iso8583_length_encoding_t)0), iso8583_field_codec_make((iso8583_format_t)0, (iso8583_field_content_t)1, (iso8583_pad_t)0), true, false);
    iso8583_field_def_t dest;
    assert(iso8583_field_def_equals(&by_value, &initial));
    CHECK_OBJECT(iso8583_field_def_t, iso8583_field_def, initial);
    assert(iso8583_field_def_init(NULL, initial.number, initial.min_len, initial.max_len, initial.length, initial.codec, initial.allow_empty, initial.required) == NULL);
    assert(iso8583_field_def_init(&dest, initial.number, initial.min_len, initial.max_len, initial.length, initial.codec, initial.allow_empty, initial.required) == &dest);
    assert(dest.number == initial.number);
    assert(dest.min_len == initial.min_len);
    assert(dest.max_len == initial.max_len);
    assert(dest.length.has_prefix == initial.length.has_prefix);
    assert(dest.codec.encoding == initial.codec.encoding);
    assert(dest.allow_empty == initial.allow_empty);
    assert(dest.required == initial.required);
    assert(obj.number == initial.number);
    assert(by_function.number == initial.number);
    iso8583_field_def_set_number(&obj, (uint16_t)2);
    assert(iso8583_field_def_get_number(&obj) == (uint16_t)2);
    iso8583_field_def_set_number(NULL, initial.number);
    assert(iso8583_field_def_get_number(NULL) == 0);
    assert(obj.min_len == initial.min_len);
    assert(by_function.min_len == initial.min_len);
    iso8583_field_def_set_min_len(&obj, (uint16_t)3);
    assert(iso8583_field_def_get_min_len(&obj) == (uint16_t)3);
    iso8583_field_def_set_min_len(NULL, initial.min_len);
    assert(iso8583_field_def_get_min_len(NULL) == 0);
    assert(obj.max_len == initial.max_len);
    assert(by_function.max_len == initial.max_len);
    iso8583_field_def_set_max_len(&obj, (uint16_t)4);
    assert(iso8583_field_def_get_max_len(&obj) == (uint16_t)4);
    iso8583_field_def_set_max_len(NULL, initial.max_len);
    assert(iso8583_field_def_get_max_len(NULL) == 0);
    assert(obj.length.has_prefix == initial.length.has_prefix);
    assert(by_function.length.has_prefix == initial.length.has_prefix);
    iso8583_field_def_set_length(&obj, iso8583_length_make(false, true, (iso8583_len_type_t)0, (iso8583_length_encoding_t)1));
    assert(iso8583_field_def_get_length(&obj).has_prefix == iso8583_length_make(false, true, (iso8583_len_type_t)0, (iso8583_length_encoding_t)1).has_prefix);
    iso8583_field_def_set_length(NULL, initial.length);
    assert(iso8583_field_def_get_length(NULL).has_prefix == 0);
    assert(obj.codec.encoding == initial.codec.encoding);
    assert(by_function.codec.encoding == initial.codec.encoding);
    iso8583_field_def_set_codec(&obj, iso8583_field_codec_make((iso8583_format_t)1, (iso8583_field_content_t)0, (iso8583_pad_t)1));
    assert(iso8583_field_def_get_codec(&obj).encoding == iso8583_field_codec_make((iso8583_format_t)1, (iso8583_field_content_t)0, (iso8583_pad_t)1).encoding);
    iso8583_field_def_set_codec(NULL, initial.codec);
    assert(iso8583_field_def_get_codec(NULL).encoding == 0);
    assert(obj.allow_empty == initial.allow_empty);
    assert(by_function.allow_empty == initial.allow_empty);
    iso8583_field_def_set_allow_empty(&obj, false);
    assert(iso8583_field_def_get_allow_empty(&obj) == false);
    iso8583_field_def_set_allow_empty(NULL, initial.allow_empty);
    assert(iso8583_field_def_get_allow_empty(NULL) == 0);
    assert(obj.required == initial.required);
    assert(by_function.required == initial.required);
    iso8583_field_def_set_required(&obj, true);
    assert(iso8583_field_def_get_required(&obj) == true);
    iso8583_field_def_set_required(NULL, initial.required);
    assert(iso8583_field_def_get_required(NULL) == 0);
}

static void check_interval_date_time(void)
{
    static const interval_date_time initial = INTERVAL_DATE_TIME_INIT(HPS_DATETIME_INIT((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), HPS_DATETIME_INIT((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    interval_date_time obj = interval_date_time_make(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    interval_date_time by_function = (interval_date_time_make)(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    interval_date_time by_value = interval_date_time_value(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    interval_date_time dest;
    assert(interval_date_time_equals(&by_value, &initial));
    CHECK_OBJECT(interval_date_time, interval_date_time, initial);
    assert(interval_date_time_init(NULL, initial.start, initial.end) == NULL);
    assert(interval_date_time_init(&dest, initial.start, initial.end) == &dest);
    assert(dest.start.year == initial.start.year);
    assert(dest.end.year == initial.end.year);
    assert(obj.start.year == initial.start.year);
    assert(by_function.start.year == initial.start.year);
    interval_date_time_set_start_value(&obj, hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    assert(interval_date_time_get_start_value(&obj).year == hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8).year);
    interval_date_time_set_start_value(NULL, initial.start);
    assert(interval_date_time_get_start_value(NULL).year == 0);
    assert(obj.end.year == initial.end.year);
    assert(by_function.end.year == initial.end.year);
    interval_date_time_set_end_value(&obj, hps_datetime_make((uint16_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8, (uint8_t)9));
    assert(interval_date_time_get_end_value(&obj).year == hps_datetime_make((uint16_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8, (uint8_t)9).year);
    interval_date_time_set_end_value(NULL, initial.end);
    assert(interval_date_time_get_end_value(NULL).year == 0);
}

static void check_terminal_display_options(void)
{
    static const terminal_display_options_t initial = TERMINAL_DISPLAY_OPTIONS_INIT((uint8_t)1, (uint8_t)2);
    terminal_display_options_t obj = terminal_display_options_make((uint8_t)1, (uint8_t)2);
    terminal_display_options_t by_function = (terminal_display_options_make)((uint8_t)1, (uint8_t)2);
    terminal_display_options_t by_value = terminal_display_options_value((uint8_t)1, (uint8_t)2);
    terminal_display_options_t dest;
    assert(terminal_display_options_equals(&by_value, &initial));
    CHECK_OBJECT(terminal_display_options_t, terminal_display_options, initial);
    assert(terminal_display_options_init(NULL, initial.compact_mode, initial.language) == NULL);
    assert(terminal_display_options_init(&dest, initial.compact_mode, initial.language) == &dest);
    assert(dest.compact_mode == initial.compact_mode);
    assert(dest.language == initial.language);
    assert(obj.compact_mode == initial.compact_mode);
    assert(by_function.compact_mode == initial.compact_mode);
    terminal_display_options_set_compact_mode(&obj, (uint8_t)2);
    assert(terminal_display_options_get_compact_mode(&obj) == (uint8_t)2);
    terminal_display_options_set_compact_mode(NULL, initial.compact_mode);
    assert(terminal_display_options_get_compact_mode(NULL) == 0);
    assert(obj.language == initial.language);
    assert(by_function.language == initial.language);
    terminal_display_options_set_language(&obj, (uint8_t)3);
    assert(terminal_display_options_get_language(&obj) == (uint8_t)3);
    terminal_display_options_set_language(NULL, initial.language);
    assert(terminal_display_options_get_language(NULL) == 0);
}

static void check_terminal_receipts_options(void)
{
    static const terminal_receipts_options_t initial = TERMINAL_RECEIPTS_OPTIONS_INIT((uint8_t)1, (uint8_t)2, (uint8_t)3);
    terminal_receipts_options_t obj = terminal_receipts_options_make((uint8_t)1, (uint8_t)2, (uint8_t)3);
    terminal_receipts_options_t by_function = (terminal_receipts_options_make)((uint8_t)1, (uint8_t)2, (uint8_t)3);
    terminal_receipts_options_t by_value = terminal_receipts_options_value((uint8_t)1, (uint8_t)2, (uint8_t)3);
    terminal_receipts_options_t dest;
    assert(terminal_receipts_options_equals(&by_value, &initial));
    CHECK_OBJECT(terminal_receipts_options_t, terminal_receipts_options, initial);
    assert(terminal_receipts_options_init(NULL, initial.customer_mode, initial.merchant_mode, initial.bill_mode) == NULL);
    assert(terminal_receipts_options_init(&dest, initial.customer_mode, initial.merchant_mode, initial.bill_mode) == &dest);
    assert(dest.customer_mode == initial.customer_mode);
    assert(dest.merchant_mode == initial.merchant_mode);
    assert(dest.bill_mode == initial.bill_mode);
    assert(obj.customer_mode == initial.customer_mode);
    assert(by_function.customer_mode == initial.customer_mode);
    terminal_receipts_options_set_customer_mode(&obj, (uint8_t)2);
    assert(terminal_receipts_options_get_customer_mode(&obj) == (uint8_t)2);
    terminal_receipts_options_set_customer_mode(NULL, initial.customer_mode);
    assert(terminal_receipts_options_get_customer_mode(NULL) == 0);
    assert(obj.merchant_mode == initial.merchant_mode);
    assert(by_function.merchant_mode == initial.merchant_mode);
    terminal_receipts_options_set_merchant_mode(&obj, (uint8_t)3);
    assert(terminal_receipts_options_get_merchant_mode(&obj) == (uint8_t)3);
    terminal_receipts_options_set_merchant_mode(NULL, initial.merchant_mode);
    assert(terminal_receipts_options_get_merchant_mode(NULL) == 0);
    assert(obj.bill_mode == initial.bill_mode);
    assert(by_function.bill_mode == initial.bill_mode);
    terminal_receipts_options_set_bill_mode(&obj, (uint8_t)4);
    assert(terminal_receipts_options_get_bill_mode(&obj) == (uint8_t)4);
    terminal_receipts_options_set_bill_mode(NULL, initial.bill_mode);
    assert(terminal_receipts_options_get_bill_mode(NULL) == 0);
}

static void check_terminal_sales_options(void)
{
    static const terminal_sales_options_t initial = TERMINAL_SALES_OPTIONS_INIT((uint8_t)1, (uint8_t)2);
    terminal_sales_options_t obj = terminal_sales_options_make((uint8_t)1, (uint8_t)2);
    terminal_sales_options_t by_function = (terminal_sales_options_make)((uint8_t)1, (uint8_t)2);
    terminal_sales_options_t by_value = terminal_sales_options_value((uint8_t)1, (uint8_t)2);
    terminal_sales_options_t dest;
    assert(terminal_sales_options_equals(&by_value, &initial));
    CHECK_OBJECT(terminal_sales_options_t, terminal_sales_options, initial);
    assert(terminal_sales_options_init(NULL, initial.purchase_mode, initial.purchase_id_is_national_id) == NULL);
    assert(terminal_sales_options_init(&dest, initial.purchase_mode, initial.purchase_id_is_national_id) == &dest);
    assert(dest.purchase_mode == initial.purchase_mode);
    assert(dest.purchase_id_is_national_id == initial.purchase_id_is_national_id);
    assert(obj.purchase_mode == initial.purchase_mode);
    assert(by_function.purchase_mode == initial.purchase_mode);
    terminal_sales_options_set_purchase_mode(&obj, (uint8_t)2);
    assert(terminal_sales_options_get_purchase_mode(&obj) == (uint8_t)2);
    terminal_sales_options_set_purchase_mode(NULL, initial.purchase_mode);
    assert(terminal_sales_options_get_purchase_mode(NULL) == 0);
    assert(obj.purchase_id_is_national_id == initial.purchase_id_is_national_id);
    assert(by_function.purchase_id_is_national_id == initial.purchase_id_is_national_id);
    terminal_sales_options_set_purchase_id_is_national_id(&obj, (uint8_t)3);
    assert(terminal_sales_options_get_purchase_id_is_national_id(&obj) == (uint8_t)3);
    terminal_sales_options_set_purchase_id_is_national_id(NULL, initial.purchase_id_is_national_id);
    assert(terminal_sales_options_get_purchase_id_is_national_id(NULL) == 0);
}

static void check_terminal_options(void)
{
    static const terminal_options_t initial = TERMINAL_OPTIONS_INIT(TERMINAL_DISPLAY_OPTIONS_INIT((uint8_t)1, (uint8_t)2), TERMINAL_RECEIPTS_OPTIONS_INIT((uint8_t)2, (uint8_t)3, (uint8_t)4), TERMINAL_SALES_OPTIONS_INIT((uint8_t)3, (uint8_t)4));
    terminal_options_t obj = terminal_options_make(terminal_display_options_make((uint8_t)1, (uint8_t)2), terminal_receipts_options_make((uint8_t)2, (uint8_t)3, (uint8_t)4), terminal_sales_options_make((uint8_t)3, (uint8_t)4));
    terminal_options_t by_function = (terminal_options_make)(terminal_display_options_make((uint8_t)1, (uint8_t)2), terminal_receipts_options_make((uint8_t)2, (uint8_t)3, (uint8_t)4), terminal_sales_options_make((uint8_t)3, (uint8_t)4));
    terminal_options_t by_value = terminal_options_value(terminal_display_options_make((uint8_t)1, (uint8_t)2), terminal_receipts_options_make((uint8_t)2, (uint8_t)3, (uint8_t)4), terminal_sales_options_make((uint8_t)3, (uint8_t)4));
    terminal_options_t dest;
    assert(terminal_options_equals(&by_value, &initial));
    CHECK_OBJECT(terminal_options_t, terminal_options, initial);
    assert(terminal_options_init(NULL, initial.display, initial.receipts, initial.sales) == NULL);
    assert(terminal_options_init(&dest, initial.display, initial.receipts, initial.sales) == &dest);
    assert(dest.display.compact_mode == initial.display.compact_mode);
    assert(dest.receipts.customer_mode == initial.receipts.customer_mode);
    assert(dest.sales.purchase_mode == initial.sales.purchase_mode);
    assert(obj.display.compact_mode == initial.display.compact_mode);
    assert(by_function.display.compact_mode == initial.display.compact_mode);
    terminal_options_set_display(&obj, terminal_display_options_make((uint8_t)2, (uint8_t)3));
    assert(terminal_options_get_display(&obj).compact_mode == terminal_display_options_make((uint8_t)2, (uint8_t)3).compact_mode);
    terminal_options_set_display(NULL, initial.display);
    assert(terminal_options_get_display(NULL).compact_mode == 0);
    assert(obj.receipts.customer_mode == initial.receipts.customer_mode);
    assert(by_function.receipts.customer_mode == initial.receipts.customer_mode);
    terminal_options_set_receipts(&obj, terminal_receipts_options_make((uint8_t)3, (uint8_t)4, (uint8_t)5));
    assert(terminal_options_get_receipts(&obj).customer_mode == terminal_receipts_options_make((uint8_t)3, (uint8_t)4, (uint8_t)5).customer_mode);
    terminal_options_set_receipts(NULL, initial.receipts);
    assert(terminal_options_get_receipts(NULL).customer_mode == 0);
    assert(obj.sales.purchase_mode == initial.sales.purchase_mode);
    assert(by_function.sales.purchase_mode == initial.sales.purchase_mode);
    terminal_options_set_sales(&obj, terminal_sales_options_make((uint8_t)4, (uint8_t)5));
    assert(terminal_options_get_sales(&obj).purchase_mode == terminal_sales_options_make((uint8_t)4, (uint8_t)5).purchase_mode);
    terminal_options_set_sales(NULL, initial.sales);
    assert(terminal_options_get_sales(NULL).purchase_mode == 0);
}

static void check_terminal_configuration_server(void)
{
    static const terminal_configuration_server_t initial = TERMINAL_CONFIGURATION_SERVER_INIT(HPS_DATETIME_INIT((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), true, (uint8_t)3);
    terminal_configuration_server_t obj = terminal_configuration_server_make(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), true, (uint8_t)3);
    terminal_configuration_server_t by_function = (terminal_configuration_server_make)(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), true, (uint8_t)3);
    terminal_configuration_server_t by_value = terminal_configuration_server_value(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), true, (uint8_t)3);
    terminal_configuration_server_t dest;
    assert(terminal_configuration_server_equals(&by_value, &initial));
    CHECK_OBJECT(terminal_configuration_server_t, terminal_configuration_server, initial);
    assert(terminal_configuration_server_init(NULL, initial.lastConnectionDateTime, initial.need_to_connect_today, initial.today_try_count) == NULL);
    assert(terminal_configuration_server_init(&dest, initial.lastConnectionDateTime, initial.need_to_connect_today, initial.today_try_count) == &dest);
    assert(dest.lastConnectionDateTime.year == initial.lastConnectionDateTime.year);
    assert(dest.need_to_connect_today == initial.need_to_connect_today);
    assert(dest.today_try_count == initial.today_try_count);
    assert(obj.lastConnectionDateTime.year == initial.lastConnectionDateTime.year);
    assert(by_function.lastConnectionDateTime.year == initial.lastConnectionDateTime.year);
    terminal_configuration_server_set_last_connection_date_time(&obj, hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    assert(terminal_configuration_server_get_last_connection_date_time(&obj).year == hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8).year);
    terminal_configuration_server_set_last_connection_date_time(NULL, initial.lastConnectionDateTime);
    assert(terminal_configuration_server_get_last_connection_date_time(NULL).year == 0);
    assert(obj.need_to_connect_today == initial.need_to_connect_today);
    assert(by_function.need_to_connect_today == initial.need_to_connect_today);
    terminal_configuration_server_set_need_to_connect_today(&obj, false);
    assert(terminal_configuration_server_get_need_to_connect_today(&obj) == false);
    terminal_configuration_server_set_need_to_connect_today(NULL, initial.need_to_connect_today);
    assert(terminal_configuration_server_get_need_to_connect_today(NULL) == 0);
    assert(obj.today_try_count == initial.today_try_count);
    assert(by_function.today_try_count == initial.today_try_count);
    terminal_configuration_server_set_today_try_count(&obj, (uint8_t)4);
    assert(terminal_configuration_server_get_today_try_count(&obj) == (uint8_t)4);
    terminal_configuration_server_set_today_try_count(NULL, initial.today_try_count);
    assert(terminal_configuration_server_get_today_try_count(NULL) == 0);
}

static void check_terminal_tms_server(void)
{
    static const terminal_tms_server_t initial = TERMINAL_TMS_SERVER_INIT(HPS_DATETIME_INIT((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), (uint8_t)2);
    terminal_tms_server_t obj = terminal_tms_server_make(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), (uint8_t)2);
    terminal_tms_server_t by_function = (terminal_tms_server_make)(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), (uint8_t)2);
    terminal_tms_server_t by_value = terminal_tms_server_value(hps_datetime_make((uint16_t)1, (uint8_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7), (uint8_t)2);
    terminal_tms_server_t dest;
    assert(terminal_tms_server_equals(&by_value, &initial));
    CHECK_OBJECT(terminal_tms_server_t, terminal_tms_server, initial);
    assert(terminal_tms_server_init(NULL, initial.lastConnectingDateTime, initial.today_try_count) == NULL);
    assert(terminal_tms_server_init(&dest, initial.lastConnectingDateTime, initial.today_try_count) == &dest);
    assert(dest.lastConnectingDateTime.year == initial.lastConnectingDateTime.year);
    assert(dest.today_try_count == initial.today_try_count);
    assert(obj.lastConnectingDateTime.year == initial.lastConnectingDateTime.year);
    assert(by_function.lastConnectingDateTime.year == initial.lastConnectingDateTime.year);
    terminal_tms_server_set_last_connecting_date_time(&obj, hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8));
    assert(terminal_tms_server_get_last_connecting_date_time(&obj).year == hps_datetime_make((uint16_t)2, (uint8_t)3, (uint8_t)4, (uint8_t)5, (uint8_t)6, (uint8_t)7, (uint8_t)8).year);
    terminal_tms_server_set_last_connecting_date_time(NULL, initial.lastConnectingDateTime);
    assert(terminal_tms_server_get_last_connecting_date_time(NULL).year == 0);
    assert(obj.today_try_count == initial.today_try_count);
    assert(by_function.today_try_count == initial.today_try_count);
    terminal_tms_server_set_today_try_count(&obj, (uint8_t)3);
    assert(terminal_tms_server_get_today_try_count(&obj) == (uint8_t)3);
    terminal_tms_server_set_today_try_count(NULL, initial.today_try_count);
    assert(terminal_tms_server_get_today_try_count(NULL) == 0);
}

static void check_turning_ratings_setting(void)
{
    static const turning_ratings_setting initial = TURNING_RATINGS_SETTING_INIT((int)1, (int)2, (int)3);
    turning_ratings_setting obj = turning_ratings_setting_make((int)1, (int)2, (int)3);
    turning_ratings_setting by_function = (turning_ratings_setting_make)((int)1, (int)2, (int)3);
    turning_ratings_setting by_value = turning_ratings_setting_value((int)1, (int)2, (int)3);
    turning_ratings_setting dest;
    assert(turning_ratings_setting_equals(&by_value, &initial));
    CHECK_OBJECT(turning_ratings_setting, turning_ratings_setting, initial);
    assert(turning_ratings_setting_init(NULL, initial.status, initial.current_turn, initial.printing_turn_status) == NULL);
    assert(turning_ratings_setting_init(&dest, initial.status, initial.current_turn, initial.printing_turn_status) == &dest);
    assert(dest.status == initial.status);
    assert(dest.current_turn == initial.current_turn);
    assert(dest.printing_turn_status == initial.printing_turn_status);
    assert(obj.status == initial.status);
    assert(by_function.status == initial.status);
    turning_ratings_setting_set_status(&obj, (int)2);
    assert(turning_ratings_setting_get_status(&obj) == (int)2);
    turning_ratings_setting_set_status(NULL, initial.status);
    assert(turning_ratings_setting_get_status(NULL) == 0);
    assert(obj.current_turn == initial.current_turn);
    assert(by_function.current_turn == initial.current_turn);
    turning_ratings_setting_set_current_turn(&obj, (int)3);
    assert(turning_ratings_setting_get_current_turn(&obj) == (int)3);
    turning_ratings_setting_set_current_turn(NULL, initial.current_turn);
    assert(turning_ratings_setting_get_current_turn(NULL) == 0);
    assert(obj.printing_turn_status == initial.printing_turn_status);
    assert(by_function.printing_turn_status == initial.printing_turn_status);
    turning_ratings_setting_set_printing_turn_status(&obj, (int)4);
    assert(turning_ratings_setting_get_printing_turn_status(&obj) == (int)4);
    turning_ratings_setting_set_printing_turn_status(NULL, initial.printing_turn_status);
    assert(turning_ratings_setting_get_printing_turn_status(NULL) == 0);
}

static void check_business_setting(void)
{
    static const business_setting initial = BUSINESS_SETTING_INIT(TURNING_RATINGS_SETTING_INIT((int)1, (int)2, (int)3));
    business_setting obj = business_setting_make(turning_ratings_setting_make((int)1, (int)2, (int)3));
    business_setting by_function = (business_setting_make)(turning_ratings_setting_make((int)1, (int)2, (int)3));
    business_setting by_value = business_setting_value(turning_ratings_setting_make((int)1, (int)2, (int)3));
    business_setting dest;
    assert(business_setting_equals(&by_value, &initial));
    CHECK_OBJECT(business_setting, business_setting, initial);
    assert(business_setting_init(NULL, initial.turningRatingsSetting) == NULL);
    assert(business_setting_init(&dest, initial.turningRatingsSetting) == &dest);
    assert(dest.turningRatingsSetting.status == initial.turningRatingsSetting.status);
    assert(obj.turningRatingsSetting.status == initial.turningRatingsSetting.status);
    assert(by_function.turningRatingsSetting.status == initial.turningRatingsSetting.status);
    business_setting_set_turning_ratings_setting(&obj, turning_ratings_setting_make((int)2, (int)3, (int)4));
    assert(business_setting_get_turning_ratings_setting(&obj).status == turning_ratings_setting_make((int)2, (int)3, (int)4).status);
    business_setting_set_turning_ratings_setting(NULL, initial.turningRatingsSetting);
    assert(business_setting_get_turning_ratings_setting(NULL).status == 0);
}

static void check_lcd_information(void)
{
    static const lcd_information initial = LCD_INFORMATION_INIT((unsigned int)1, (unsigned int)2);
    lcd_information obj = lcd_information_make((unsigned int)1, (unsigned int)2);
    lcd_information by_function = (lcd_information_make)((unsigned int)1, (unsigned int)2);
    lcd_information by_value = lcd_information_value((unsigned int)1, (unsigned int)2);
    lcd_information dest;
    assert(lcd_information_equals(&by_value, &initial));
    CHECK_OBJECT(lcd_information, lcd_information, initial);
    assert(lcd_information_init(NULL, initial.width, initial.height) == NULL);
    assert(lcd_information_init(&dest, initial.width, initial.height) == &dest);
    assert(dest.width == initial.width);
    assert(dest.height == initial.height);
    assert(obj.width == initial.width);
    assert(by_function.width == initial.width);
    lcd_information_set_width(&obj, (unsigned int)2);
    assert(lcd_information_get_width(&obj) == (unsigned int)2);
    lcd_information_set_width(NULL, initial.width);
    assert(lcd_information_get_width(NULL) == 0);
    assert(obj.height == initial.height);
    assert(by_function.height == initial.height);
    lcd_information_set_height(&obj, (unsigned int)3);
    assert(lcd_information_get_height(&obj) == (unsigned int)3);
    lcd_information_set_height(NULL, initial.height);
    assert(lcd_information_get_height(NULL) == 0);
}

static void check_device(void)
{
    static const device initial = DEVICE_INIT((unsigned char)1, (unsigned char)2, (unsigned char)3);
    device obj = device_make((unsigned char)1, (unsigned char)2, (unsigned char)3);
    device by_function = (device_make)((unsigned char)1, (unsigned char)2, (unsigned char)3);
    device by_value = device_value((unsigned char)1, (unsigned char)2, (unsigned char)3);
    device dest;
    assert(device_equals(&by_value, &initial));
    CHECK_OBJECT(device, device, initial);
    assert(device_init(NULL, initial.model, initial.has_contactless_reader, initial.has_contact_reader) == NULL);
    assert(device_init(&dest, initial.model, initial.has_contactless_reader, initial.has_contact_reader) == &dest);
    assert(dest.model == initial.model);
    assert(dest.has_contactless_reader == initial.has_contactless_reader);
    assert(dest.has_contact_reader == initial.has_contact_reader);
    assert(obj.model == initial.model);
    assert(by_function.model == initial.model);
    device_set_model(&obj, (unsigned char)2);
    assert(device_get_model(&obj) == (unsigned char)2);
    device_set_model(NULL, initial.model);
    assert(device_get_model(NULL) == 0);
    assert(obj.has_contactless_reader == initial.has_contactless_reader);
    assert(by_function.has_contactless_reader == initial.has_contactless_reader);
    device_set_has_contactless_reader(&obj, (unsigned char)3);
    assert(device_get_has_contactless_reader(&obj) == (unsigned char)3);
    device_set_has_contactless_reader(NULL, initial.has_contactless_reader);
    assert(device_get_has_contactless_reader(NULL) == 0);
    assert(obj.has_contact_reader == initial.has_contact_reader);
    assert(by_function.has_contact_reader == initial.has_contact_reader);
    device_set_has_contact_reader(&obj, (unsigned char)4);
    assert(device_get_has_contact_reader(&obj) == (unsigned char)4);
    device_set_has_contact_reader(NULL, initial.has_contact_reader);
    assert(device_get_has_contact_reader(NULL) == 0);
}

static void check_timer(void)
{
    static const Timer initial = TIMER_INIT((unsigned short)1, (unsigned char)2);
    Timer obj = timer_make((unsigned short)1, (unsigned char)2);
    Timer by_function = (timer_make)((unsigned short)1, (unsigned char)2);
    Timer by_value = timer_value((unsigned short)1, (unsigned char)2);
    Timer dest;
    assert(timer_equals(&by_value, &initial));
    CHECK_OBJECT(Timer, timer, initial);
    assert(timer_init(NULL, initial.timeout, initial.timer_number) == NULL);
    assert(timer_init(&dest, initial.timeout, initial.timer_number) == &dest);
    assert(dest.timeout == initial.timeout);
    assert(dest.timer_number == initial.timer_number);
    assert(obj.timeout == initial.timeout);
    assert(by_function.timeout == initial.timeout);
    timer_set_time_out(&obj, (unsigned short)2);
    assert(timer_get_time_out(&obj) == (unsigned short)2);
    timer_set_time_out(NULL, initial.timeout);
    assert(timer_get_time_out(NULL) == 0);
    assert(obj.timer_number == initial.timer_number);
    assert(by_function.timer_number == initial.timer_number);
    timer_set_timer_number(&obj, (unsigned char)3);
    assert(timer_get_timer_number(&obj) == (unsigned char)3);
    timer_set_timer_number(NULL, initial.timer_number);
    assert(timer_get_timer_number(NULL) == 0);
}

static void check_wl_status(void)
{
    static const wl_status_t initial = WL_STATUS_INIT(false, (int)2, (int)3, (unsigned char)4, false, true, (unsigned char)7);
    wl_status_t obj = wl_status_make(false, (int)2, (int)3, (unsigned char)4, false, true, (unsigned char)7);
    wl_status_t by_function = (wl_status_make)(false, (int)2, (int)3, (unsigned char)4, false, true, (unsigned char)7);
    wl_status_t by_value = wl_status_value(false, (int)2, (int)3, (unsigned char)4, false, true, (unsigned char)7);
    wl_status_t dest;
    assert(wl_status_equals(&by_value, &initial));
    CHECK_OBJECT(wl_status_t, wl_status, initial);
    assert(wl_status_init(NULL, initial.sim_initialized, initial.ppp_result, initial.signal_result, initial.signal_bars, initial.signal_valid, initial.held, initial.sample) == NULL);
    assert(wl_status_init(&dest, initial.sim_initialized, initial.ppp_result, initial.signal_result, initial.signal_bars, initial.signal_valid, initial.held, initial.sample) == &dest);
    assert(dest.sim_initialized == initial.sim_initialized);
    assert(dest.ppp_result == initial.ppp_result);
    assert(dest.signal_result == initial.signal_result);
    assert(dest.signal_bars == initial.signal_bars);
    assert(dest.signal_valid == initial.signal_valid);
    assert(dest.held == initial.held);
    assert(dest.sample == initial.sample);
    assert(obj.sim_initialized == initial.sim_initialized);
    assert(by_function.sim_initialized == initial.sim_initialized);
    wl_status_set_sim_initialized(&obj, true);
    assert(wl_status_get_sim_initialized(&obj) == true);
    wl_status_set_sim_initialized(NULL, initial.sim_initialized);
    assert(wl_status_get_sim_initialized(NULL) == 0);
    assert(obj.ppp_result == initial.ppp_result);
    assert(by_function.ppp_result == initial.ppp_result);
    wl_status_set_ppp_result(&obj, (int)3);
    assert(wl_status_get_ppp_result(&obj) == (int)3);
    wl_status_set_ppp_result(NULL, initial.ppp_result);
    assert(wl_status_get_ppp_result(NULL) == 0);
    assert(obj.signal_result == initial.signal_result);
    assert(by_function.signal_result == initial.signal_result);
    wl_status_set_signal_result(&obj, (int)4);
    assert(wl_status_get_signal_result(&obj) == (int)4);
    wl_status_set_signal_result(NULL, initial.signal_result);
    assert(wl_status_get_signal_result(NULL) == 0);
    assert(obj.signal_bars == initial.signal_bars);
    assert(by_function.signal_bars == initial.signal_bars);
    wl_status_set_signal_bars(&obj, (unsigned char)5);
    assert(wl_status_get_signal_bars(&obj) == (unsigned char)5);
    wl_status_set_signal_bars(NULL, initial.signal_bars);
    assert(wl_status_get_signal_bars(NULL) == 0);
    assert(obj.signal_valid == initial.signal_valid);
    assert(by_function.signal_valid == initial.signal_valid);
    wl_status_set_signal_valid(&obj, true);
    assert(wl_status_get_signal_valid(&obj) == true);
    wl_status_set_signal_valid(NULL, initial.signal_valid);
    assert(wl_status_get_signal_valid(NULL) == 0);
    assert(obj.held == initial.held);
    assert(by_function.held == initial.held);
    wl_status_set_held(&obj, false);
    assert(wl_status_get_held(&obj) == false);
    wl_status_set_held(NULL, initial.held);
    assert(wl_status_get_held(NULL) == 0);
    assert(obj.sample == initial.sample);
    assert(by_function.sample == initial.sample);
    wl_status_set_sample(&obj, (unsigned char)8);
    assert(wl_status_get_sample(&obj) == (unsigned char)8);
    wl_status_set_sample(NULL, initial.sample);
    assert(wl_status_get_sample(NULL) == 0);
}

static void check_net_endpoint(void)
{
    static const net_endpoint_t initial = NET_ENDPOINT_INIT(label, (uint16_t)2, (net_transport_proto)0, true, false);
    net_endpoint_t obj = net_endpoint_make(label, (uint16_t)2, (net_transport_proto)0, true, false);
    net_endpoint_t by_function = (net_endpoint_make)(label, (uint16_t)2, (net_transport_proto)0, true, false);
    net_endpoint_t by_value = net_endpoint_value(label, (uint16_t)2, (net_transport_proto)0, true, false);
    net_endpoint_t dest;
    assert(net_endpoint_equals(&by_value, &initial));
    CHECK_OBJECT(net_endpoint_t, net_endpoint, initial);
    assert(net_endpoint_init(NULL, initial.ip, initial.port, initial.proto, initial.bind_lan_if, initial.init_ssl) == NULL);
    assert(net_endpoint_init(&dest, initial.ip, initial.port, initial.proto, initial.bind_lan_if, initial.init_ssl) == &dest);
    assert(dest.ip == initial.ip);
    assert(dest.port == initial.port);
    assert(dest.proto == initial.proto);
    assert(dest.bind_lan_if == initial.bind_lan_if);
    assert(dest.init_ssl == initial.init_ssl);
    assert(obj.ip == initial.ip);
    assert(by_function.ip == initial.ip);
    net_endpoint_set_ip(&obj, label);
    assert(net_endpoint_get_ip(&obj) == label);
    net_endpoint_set_ip(NULL, initial.ip);
    assert(net_endpoint_get_ip(NULL) == 0);
    assert(obj.port == initial.port);
    assert(by_function.port == initial.port);
    net_endpoint_set_port(&obj, (uint16_t)3);
    assert(net_endpoint_get_port(&obj) == (uint16_t)3);
    net_endpoint_set_port(NULL, initial.port);
    assert(net_endpoint_get_port(NULL) == 0);
    assert(obj.proto == initial.proto);
    assert(by_function.proto == initial.proto);
    net_endpoint_set_proto(&obj, (net_transport_proto)1);
    assert(net_endpoint_get_proto(&obj) == (net_transport_proto)1);
    net_endpoint_set_proto(NULL, initial.proto);
    assert(net_endpoint_get_proto(NULL) == 0);
    assert(obj.bind_lan_if == initial.bind_lan_if);
    assert(by_function.bind_lan_if == initial.bind_lan_if);
    net_endpoint_set_bind_lan_if(&obj, false);
    assert(net_endpoint_get_bind_lan_if(&obj) == false);
    net_endpoint_set_bind_lan_if(NULL, initial.bind_lan_if);
    assert(net_endpoint_get_bind_lan_if(NULL) == 0);
    assert(obj.init_ssl == initial.init_ssl);
    assert(by_function.init_ssl == initial.init_ssl);
    net_endpoint_set_init_ssl(&obj, true);
    assert(net_endpoint_get_init_ssl(&obj) == true);
    net_endpoint_set_init_ssl(NULL, initial.init_ssl);
    assert(net_endpoint_get_init_ssl(NULL) == 0);
}

static void check_pal_terminal_capabilities(void)
{
    static const pal_terminal_capabilities_t initial = PAL_TERMINAL_CAPABILITIES_INIT(false, true, false, true, false, true);
    pal_terminal_capabilities_t obj = pal_terminal_capabilities_make(false, true, false, true, false, true);
    pal_terminal_capabilities_t by_function = (pal_terminal_capabilities_make)(false, true, false, true, false, true);
    pal_terminal_capabilities_t by_value = pal_terminal_capabilities_value(false, true, false, true, false, true);
    pal_terminal_capabilities_t dest;
    assert(pal_terminal_capabilities_equals(&by_value, &initial));
    CHECK_OBJECT(pal_terminal_capabilities_t, pal_terminal_capabilities, initial);
    assert(pal_terminal_capabilities_init(NULL, initial.has_modem, initial.has_ethernet, initial.has_cellular, initial.has_wifi, initial.has_contactless, initial.has_contact) == NULL);
    assert(pal_terminal_capabilities_init(&dest, initial.has_modem, initial.has_ethernet, initial.has_cellular, initial.has_wifi, initial.has_contactless, initial.has_contact) == &dest);
    assert(dest.has_modem == initial.has_modem);
    assert(dest.has_ethernet == initial.has_ethernet);
    assert(dest.has_cellular == initial.has_cellular);
    assert(dest.has_wifi == initial.has_wifi);
    assert(dest.has_contactless == initial.has_contactless);
    assert(dest.has_contact == initial.has_contact);
    assert(obj.has_modem == initial.has_modem);
    assert(by_function.has_modem == initial.has_modem);
    pal_terminal_capabilities_set_has_modem(&obj, true);
    assert(pal_terminal_capabilities_get_has_modem(&obj) == true);
    pal_terminal_capabilities_set_has_modem(NULL, initial.has_modem);
    assert(pal_terminal_capabilities_get_has_modem(NULL) == 0);
    assert(obj.has_ethernet == initial.has_ethernet);
    assert(by_function.has_ethernet == initial.has_ethernet);
    pal_terminal_capabilities_set_has_ethernet(&obj, false);
    assert(pal_terminal_capabilities_get_has_ethernet(&obj) == false);
    pal_terminal_capabilities_set_has_ethernet(NULL, initial.has_ethernet);
    assert(pal_terminal_capabilities_get_has_ethernet(NULL) == 0);
    assert(obj.has_cellular == initial.has_cellular);
    assert(by_function.has_cellular == initial.has_cellular);
    pal_terminal_capabilities_set_has_cellular(&obj, true);
    assert(pal_terminal_capabilities_get_has_cellular(&obj) == true);
    pal_terminal_capabilities_set_has_cellular(NULL, initial.has_cellular);
    assert(pal_terminal_capabilities_get_has_cellular(NULL) == 0);
    assert(obj.has_wifi == initial.has_wifi);
    assert(by_function.has_wifi == initial.has_wifi);
    pal_terminal_capabilities_set_has_wifi(&obj, false);
    assert(pal_terminal_capabilities_get_has_wifi(&obj) == false);
    pal_terminal_capabilities_set_has_wifi(NULL, initial.has_wifi);
    assert(pal_terminal_capabilities_get_has_wifi(NULL) == 0);
    assert(obj.has_contactless == initial.has_contactless);
    assert(by_function.has_contactless == initial.has_contactless);
    pal_terminal_capabilities_set_has_contactless(&obj, true);
    assert(pal_terminal_capabilities_get_has_contactless(&obj) == true);
    pal_terminal_capabilities_set_has_contactless(NULL, initial.has_contactless);
    assert(pal_terminal_capabilities_get_has_contactless(NULL) == 0);
    assert(obj.has_contact == initial.has_contact);
    assert(by_function.has_contact == initial.has_contact);
    pal_terminal_capabilities_set_has_contact(&obj, false);
    assert(pal_terminal_capabilities_get_has_contact(&obj) == false);
    pal_terminal_capabilities_set_has_contact(NULL, initial.has_contact);
    assert(pal_terminal_capabilities_get_has_contact(NULL) == 0);
}

static void check_pal_model_features(void)
{
    static const pal_model_features_t initial = PAL_MODEL_FEATURES_INIT(false, true, false, true);
    pal_model_features_t obj = pal_model_features_make_from_flags(false, true, false, true);
    pal_model_features_t by_function = (pal_model_features_make_from_flags)(false, true, false, true);
    pal_model_features_t by_value = pal_model_features_value_from_flags(false, true, false, true);
    pal_model_features_t dest;
    assert(pal_model_features_equals(&by_value, &initial));
    CHECK_OBJECT(pal_model_features_t, pal_model_features, initial);
    assert(pal_model_features_init_from_flags(NULL, initial.color, initial.fixed_link, initial.reconnect_before_followup, initial.reconnect_on_low_power) == NULL);
    assert(pal_model_features_init_from_flags(&dest, initial.color, initial.fixed_link, initial.reconnect_before_followup, initial.reconnect_on_low_power) == &dest);
    assert(dest.color == initial.color);
    assert(dest.fixed_link == initial.fixed_link);
    assert(dest.reconnect_before_followup == initial.reconnect_before_followup);
    assert(dest.reconnect_on_low_power == initial.reconnect_on_low_power);
    assert(obj.color == initial.color);
    assert(by_function.color == initial.color);
    pal_model_features_set_color(&obj, true);
    assert(pal_model_features_get_color(&obj) == true);
    pal_model_features_set_color(NULL, initial.color);
    assert(pal_model_features_get_color(NULL) == 0);
    assert(obj.fixed_link == initial.fixed_link);
    assert(by_function.fixed_link == initial.fixed_link);
    pal_model_features_set_fixed_link(&obj, false);
    assert(pal_model_features_get_fixed_link(&obj) == false);
    pal_model_features_set_fixed_link(NULL, initial.fixed_link);
    assert(pal_model_features_get_fixed_link(NULL) == 0);
    assert(obj.reconnect_before_followup == initial.reconnect_before_followup);
    assert(by_function.reconnect_before_followup == initial.reconnect_before_followup);
    pal_model_features_set_reconnect_before_followup(&obj, true);
    assert(pal_model_features_get_reconnect_before_followup(&obj) == true);
    pal_model_features_set_reconnect_before_followup(NULL, initial.reconnect_before_followup);
    assert(pal_model_features_get_reconnect_before_followup(NULL) == 0);
    assert(obj.reconnect_on_low_power == initial.reconnect_on_low_power);
    assert(by_function.reconnect_on_low_power == initial.reconnect_on_low_power);
    pal_model_features_set_reconnect_on_low_power(&obj, false);
    assert(pal_model_features_get_reconnect_on_low_power(&obj) == false);
    pal_model_features_set_reconnect_on_low_power(NULL, initial.reconnect_on_low_power);
    assert(pal_model_features_get_reconnect_on_low_power(NULL) == 0);
}


static void check_special_cases(void)
{
    static const hps_range_test_int_t initial = HPS_RANGE_INIT(-2, 8);
    hps_range_test_int_t range = hps_range_make(test_int, initial.first, initial.last);
    size_t w = 128u, h = 64u;
    hps_size_t size = hps_size_make(w++, h++);
    hps_coordinate_t pt = HPS_COORDINATE_INIT(0u, 0u);
    hps_bytes_view bv = hps_bytes_view_make(NULL, 5u);
    hps_str_view sv = hps_str_view_make(NULL, 5u);
    iso8583_mti_t mti = iso8583_mti_make('0', '2', '0', '0', ISO_FMT_BCD);
    interval_date_time iv;
    merchant_t shop;
    static const uint8_t bytes[] = {1u, 2u};
#if HPS_C_IS_C99
    const hps_size_t *p = &hps_size_make(128u, 64u);
    assert(p->height == 64u);
#endif
    assert(hps_range_test_int_contains(&range, 3));
    hps_range_test_int_set_first(&range, -1);
    hps_range_test_int_set_last(&range, 4);
    assert(hps_range_test_int_get_first(&range) == -1);
    assert(hps_range_test_int_get_last(&range) == 4);
    assert(w == 129u && h == 65u && size.width == 128u && size.height == 64u);
    size = hps_size_make((size_t)-1, 0u);
    assert(hps_size_get_width(&size) == (size_t)-1);
    pt = hps_coordinate_make(UINT32_MAX, 0u);
    assert(hps_coordinate_get_x(&pt) == UINT32_MAX);
    assert(!bv.data && !bv.length && sv.data && !sv.data[0] && !sv.length);
    hps_str_view_set(&sv, label, 4u);
    hps_bytes_view_set(&bv, bytes, 2u);
    assert(hps_bytes_view_get_data(&bv) == bytes && hps_bytes_view_get_length(&bv) == 2u);
    assert(hps_str_view_get_data(&sv) == label && hps_str_view_get_length(&sv) == 4u);
    assert(!iso8583_mti_set_digit(&mti, 4u, '1'));
    assert(!iso8583_mti_set_digit(&mti, 0u, 'X'));
    assert(iso8583_mti_set_digit(&mti, 1u, '1'));
    assert(iso8583_mti_get_digit(&mti, 1u) == '1' && iso8583_mti_get_digit(&mti, 4u) == 0u);
    iso8583_mti_set_format(&mti, ISO_FMT_ASCII);
    assert(iso8583_mti_get_format(&mti) == ISO_FMT_ASCII);
    interval_date_time_set_start(&iv, 2026, 12, 1, 9, 0, 0, 2);
    assert(iv.start.year == 2026u && iv.start.month == 12u);
    interval_date_time_set_end_value(&iv, iv.start);
    assert(iv.end.year == iv.start.year);
    merchant_model_set_id(&shop, "01");
    assert(merchant_model_get_id(&shop)[1] == '1');
    merchant_model_reset_id(&shop);
    assert(merchant_model_get_id(&shop)[0] == 0);
}

static void check_in_place(void)
{
    hps_coordinate_t point;
    size_t x = 5u, y = 10u;
    hps_coordinate_t *g = hps_coordinate_init(&point, x++, y++);
    iso8583_mti_t mti;
    pal_model_features_t model;
    hps_str_view sv;
    hps_bytes_view bv;
    static const uint8_t bytes[] = {7u, 8u};
    hps_range_test_int_t range;
    sample_ro_t ro;
    sample_rw_t rw;
    sample_pair_t pair;
    sample_fixed_map_t fm;
    sample_map_t map;
    sample_fixed_vector_t fv;
    sample_vector_t v;
    int a[3] = {1, 2, 3}, b[3] = {4, 5, 6};

    assert(g == &point && x == 6u && y == 11u);
    assert(g->x == 5u && g->y == 10u);
    assert(hps_coordinate_init(g, 9u, 2u) == g);
    if (sizeof(size_t) > sizeof(uint32_t)) {
        size_t too_large = (size_t)UINT32_MAX;
        ++too_large;
        assert(!hps_coordinate_init(g, too_large, 3u));
        assert(!hps_coordinate_init(g, 1u, too_large));
        assert(g->x == 9u && g->y == 2u);
    }
    assert(hps_coordinate_init(g, (size_t)UINT32_MAX, 0u) == g);
    assert(g->x == (uint32_t)(size_t)UINT32_MAX && g->y == 0u);
    assert(!iso8583_mti_init(NULL, '0', '1', '0', '0', ISO_FMT_ASCII));
    assert(iso8583_mti_init(&mti, '0', '1', '0', '0', ISO_FMT_ASCII) == &mti);
    assert(mti.digits[1] == '1' && mti.format == ISO_FMT_ASCII);
    assert(!pal_model_features_init(NULL, DEVICE_MODEL_S80_COLOR));
    assert(pal_model_features_init(&model, DEVICE_MODEL_S80_COLOR) == &model);
    assert(model.color && !model.fixed_link);
    assert(hps_str_view_init(&sv, label, 4u) == &sv && sv.data == label && sv.length == 4u);
    assert(hps_str_view_init(&sv, NULL, 4u) == &sv && !sv.length && !sv.data[0]);
    assert(!hps_str_view_init(NULL, label, 4u));
    assert(hps_bytes_view_init(&bv, bytes, 2u) == &bv && bv.data == bytes && bv.length == 2u);
    assert(hps_bytes_view_init(&bv, NULL, 2u) == &bv && !bv.length && !bv.data);
    assert(!hps_bytes_view_init(NULL, bytes, 2u));
    assert(hps_range_test_int_init(&range, -1, 3) == &range && range.first == -1 && range.last == 3);
    assert(sample_ro_init(&ro, a, 3u) == &ro && ro.data == a && ro.len == 3u);
    assert(sample_rw_init(&rw, b, 3u) == &rw && rw.data == b && rw.len == 3u);
    assert(sample_pair_init(&pair, 2, 5) == &pair && pair.key == 2 && pair.value == 5);
    assert(sample_fixed_map_init(&fm) == &fm && fm.len == 0u);
    assert(sample_map_init(&map, a, b, 3u) == &map && map.keys == a && map.values == b);
    assert(sample_fixed_vector_init(&fv) == &fv && fv.len == 0u);
    assert(sample_vector_init(&v, a, 3u) == &v && v.data == a && v.cap == 3u && !v.len);
    assert(!hps_range_test_int_init(NULL, 1, 2));
    assert(!sample_ro_init(NULL, a, 3u) && !sample_rw_init(NULL, a, 3u));
    assert(!sample_pair_init(NULL, 1, 2) && !sample_map_init(NULL, a, b, 3u));
    assert(!sample_fixed_map_init(NULL) && !sample_fixed_vector_init(NULL));
    assert(!sample_vector_init(NULL, a, 3u));
}

int main(void)
{
    check_object_api();
    check_in_place();
    check_hps_coordinate();
    check_hps_size();
    check_hps_datetime();
    check_hps_interval_datetime();
    check_hps_timeout();
    check_hps_timer_snapshot();
    check_hps_mempool_stats();
    check_hps_net_endpoint();
    check_hps_input_spec();
    check_hps_i18n_language();
    check_iso8583_length();
    check_iso8583_field_codec();
    check_iso8583_field_def();
    check_interval_date_time();
    check_terminal_display_options();
    check_terminal_receipts_options();
    check_terminal_sales_options();
    check_terminal_options();
    check_terminal_configuration_server();
    check_terminal_tms_server();
    check_turning_ratings_setting();
    check_business_setting();
    check_lcd_information();
    check_device();
    check_timer();
    check_wl_status();
    check_net_endpoint();
    check_pal_terminal_capabilities();
    check_pal_model_features();
    check_special_cases();
    return 0;
}

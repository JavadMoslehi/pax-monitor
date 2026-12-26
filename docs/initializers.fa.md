# مقداردهی در حافظهٔ فراخواننده

برای نام‌های عددی و قرارداد متدها [راهنمای Object API](object-api.fa.md) را ببینید.

در C89 برای گرفتن اشاره‌گر به مقدار جدید، ابتدا خود شیء را تعریف کنید. گرفتن آدرس مستقیم خروجی تابعی مثل `&hps_coordinate_make(5u, 10u)` مجاز نیست.

```c
#include "hps/geometry/coordinate.h"
#include "hps/geometry/size.h"

int example(size_t x, size_t y)
{
    hps_coordinate_t point;
    hps_size_t size;
    hps_coordinate_t *g = hps_coordinate_init(&point, x, y);
    hps_size_t *s = hps_size_init(&size, 128u, 64u);

    if (g == NULL || s == NULL) return 0;
    return g->x < s->width && g->y < s->height;
}
```

- تابع‌های جدید در حافظه‌ای که به عنوان `self` می‌دهید می‌نویسند و در صورت موفقیت همان آدرس را برمی‌گردانند. اگر مقصد `NULL` باشد خروجی هم `NULL` است.
- طول عمر اشاره‌گر تابع طول عمر شیء مقصد است. در این مثال بعد از خروج از تابع نباید از آدرس `point` یا `size` استفاده کرد. برای استفاده در تابع بیرونی، حافظهٔ مقصد را در همان تابع بیرونی تعریف کنید و آدرسش را به تابع داخلی بدهید.
- `hps_coordinate_init` ورودی‌های `size_t` را پیش از ذخیره در فیلدهای `uint32_t` بررسی می‌کند. اگر هر کدام در ۳۲ بیت جا نشود، خروجی `NULL` است و هیچ فیلدی تغییر نمی‌کند.
- برای مقداردهی ثابت در محل تعریف می‌توانید از `HPS_COORDINATE_INIT` و برای دریافت ساختار به صورت مقداری از `hps_coordinate_make` استفاده کنید. [راهنمای ساختارها](value-objects.fa.md) جزئیات بیشتری دارد.
- اشاره‌گرهای داده در نماهای رشته و بایت مالک حافظه نیستند. دادهٔ اصلی باید تا پایان استفاده از نما معتبر بماند. مبدأ تهی یک نمای خالی می‌سازد.
- `transaction_init` تمام اطلاعات قبلی ساختار را پاک و تاریخ، زمان و مقادیر اولیه را تنظیم می‌کند. از آن فقط برای آغاز تراکنش جدید استفاده کنید.
- تابع‌های دارای قرارداد قبلی مثل `hps_timer_init` همچنان طبق همان قرارداد کار می‌کنند.

## فهرست تابع‌های جدید

برای هر ردیف، اعلان در هدر و پیاده‌سازی در فایل C مربوط به همان نوع قرار دارد.

| نوع | تابع | هدر |
| --- | --- | --- |
| `hps_coordinate_t` | `hps_coordinate_init` | [`coordinate.h`](../Inc/hps/geometry/coordinate.h) |
| `hps_size_t` | `hps_size_init` | [`size.h`](../Inc/hps/geometry/size.h) |
| `hps_datetime_t` | `hps_datetime_init` | [`hps_datetime_type.h`](../Inc/hps/time/hps_datetime_type.h) |
| `hps_interval_datetime_t` | `hps_interval_datetime_init` | [`hps_interval_datetime.h`](../Inc/hps/time/hps_interval_datetime.h) |
| `hps_timeout_t` | `hps_timeout_init` | [`hps_timeout.h`](../Inc/hps/time/hps_timeout.h) |
| `hps_timer_snapshot_t` | `hps_timer_snapshot_init` | [`hps_timer_snapshot.h`](../Inc/hps/time/hps_timer_snapshot.h) |
| `hps_mempool_stats` | `hps_mempool_stats_init` | [`hps_mempool_stats.h`](../Inc/hps/memory/hps_mempool_stats.h) |
| `hps_net_endpoint_t` | `hps_net_endpoint_init` | [`hps_net_endpoint.h`](../Inc/hps/net/hps_net_endpoint.h) |
| `hps_input_spec_t` | `hps_input_spec_init` | [`hps_input_spec.h`](../Inc/hps/ui/hps_input_spec.h) |
| `hps_i18n_language_t` | `hps_i18n_language_init` | [`hps_i18n.h`](../Inc/hps/i18n/hps_i18n.h) |
| `iso8583_length_t` | `iso8583_length_init` | [`iso8583_length.h`](../Inc/hps/iso8583/iso8583_length.h) |
| `iso8583_field_codec_t` | `iso8583_field_codec_init` | [`iso8583_field_codec.h`](../Inc/hps/iso8583/iso8583_field_codec.h) |
| `iso8583_field_def_t` | `iso8583_field_def_init` | [`iso8583_field_def.h`](../Inc/hps/iso8583/iso8583_field_def.h) |
| `interval_date_time` | `interval_date_time_init` | [`interval_date_time.h`](../Inc/app/time/interval_date_time.h) |
| `terminal_display_options_t` | `terminal_display_options_init` | [`terminal_display_options.h`](../Inc/app/config/terminal_display_options.h) |
| `terminal_receipts_options_t` | `terminal_receipts_options_init` | [`terminal_receipts_options.h`](../Inc/app/config/terminal_receipts_options.h) |
| `terminal_sales_options_t` | `terminal_sales_options_init` | [`terminal_sales_options.h`](../Inc/app/config/terminal_sales_options.h) |
| `terminal_options_t` | `terminal_options_init` | [`terminal_options.h`](../Inc/app/config/terminal_options.h) |
| `terminal_configuration_server_t` | `terminal_configuration_server_init` | [`terminal_configuration_server.h`](../Inc/app/config/terminal_configuration_server.h) |
| `terminal_tms_server_t` | `terminal_tms_server_init` | [`terminal_tms_server.h`](../Inc/app/config/terminal_tms_server.h) |
| `turning_ratings_setting` | `turning_ratings_setting_init` | [`turning_ratings_setting.h`](../Inc/app/config/turning_ratings_setting.h) |
| `business_setting` | `business_setting_init` | [`business_setting.h`](../Inc/app/config/business_setting.h) |
| `lcd_information` | `lcd_information_init` | [`lcd_information.h`](../Inc/hal/device/lcd_information.h) |
| `device` | `device_init` | [`device.h`](../Inc/hal/device/device.h) |
| `Timer` | `timer_init` | [`hal_timer.h`](../Inc/hal/device/hal_timer.h) |
| `wl_status_t` | `wl_status_init` | [`mobile_link.h`](../Inc/hal/net/mobile_link.h) |
| `net_endpoint_t` | `net_endpoint_init` | [`net_endpoint.h`](../Inc/hal/net/net_endpoint.h) |
| `pal_terminal_capabilities_t` | `pal_terminal_capabilities_init` | [`pal_terminal_capabilities.h`](../Inc/pal/device/pal_terminal_capabilities.h) |
| `pal_model_features_t` | `pal_model_features_init_from_flags` | [`pal_model.h`](../Inc/pal/device/pal_model.h) |
| `pal_model_features_t` | `pal_model_features_init` | [`pal_model.h`](../Inc/pal/device/pal_model.h) |
| `hps_str_view` | `hps_str_view_init` | [`hps_str_view.h`](../Inc/hps/container/hps_str_view.h) |
| `hps_bytes_view` | `hps_bytes_view_init` | [`hps_bytes_view.h`](../Inc/hps/container/hps_bytes_view.h) |
| `iso8583_mti_t` | `iso8583_mti_init` | [`iso8583_mti.h`](../Inc/hps/iso8583/iso8583_mti.h) |
| `transaction_t` | `transaction_init` | [`transaction.h`](../Inc/app/tx/transaction.h) |
| `ui_dialog_lines_t` | `ui_dialog_lines_init` | [`ui_dialog_lines.h`](../Inc/app/ui/ui_dialog_lines.h) |

## نوع‌های جنریک

ماکروهای تولیدکنندهٔ بازه، نمای آرایه، جفت کلید و مقدار، وکتور و مپ با ظرفیت ثابت یا حافظهٔ بیرونی، تابع مقداردهی را برای هر نوع تولید می‌کنند. برای نمونه اگر نام وکتور `sample_vector` باشد، تابع آن `sample_vector_init(&v, buffer, capacity)` است. تست‌های اجرایی در [test_values.c](../tests/values/test_values.c) نمونه‌های بیشتری دارند.

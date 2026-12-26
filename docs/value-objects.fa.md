# راهنمای ساخت و دسترسی به مقادیر در PAX Monitor

برای نام‌های عددی و قرارداد متدها [راهنمای Object API](object-api.fa.md) را ببینید.

مبنای تغییرات `pax-monitor(2).zip` است. در این آرشیو پوشه‌های `targets` و `switches` مورد نیاز NMAKE وجود نداشتند. همان پوشه‌ها، اسکریپت‌های ساخت، مستندات و تست‌های نسخهٔ ونون v3 به پروژه افزوده شدند. تغییرات سورس و هدرهای ارسالی روی همان نسخهٔ جدید انجام شده‌اند. برای یکپارچگی فایل‌های شیء، کل بسته را در یک مسیر تازه باز کنید و برای هر پیکربندی Rebuild بگیرید.

## انتخاب INIT یا make

`HPS_SIZE_INIT` فقط فهرست مقدارهای داخل آکولاد را تولید می‌کند. در C89 برای مقداردهی اولیهٔ یک ساختار با فهرست، اعضا باید عبارت ثابت باشند. محل تعریف تابع این قاعده را عوض نمی‌کند. در C99 و بعد از آن، متغیر محلی عادی با طول عمر خودکار می‌تواند فهرستی با مقدارهای زمان اجرا داشته باشد. متغیر محلی static همچنان باید در C با مقدارهای مجاز برای مقداردهی اولیهٔ ایستا ساخته شود.

```c
#include "hps/geometry/size.h"

hps_size_t example(size_t w, size_t h)
{
    hps_size_t fixed = HPS_SIZE_INIT(128u, 64u);
    hps_size_t current = hps_size_make(w, h);
    if (hps_size_get_width(&current) == 0u) {
        current = fixed;
    }
    hps_size_set_height(&current, 80u);
    return current;
}
```

کد بالا در C89 هم معتبر است. در آن نسخه، مقداردهی با نتیجهٔ تابعی که یک ساختار کامل برمی‌گرداند مجاز است. در تمام نسخه‌های C برای انتساب مجدد از `current = hps_size_make(w, h);` استفاده کنید. سمت راست انتساب باید یک عبارت باشد.

برای اندازه در C99 و بالاتر، `make` با `HPS_LVALUE` به یک compound literal تبدیل می‌شود. در C89 و C++، نام `make` به تابع `value` اشاره می‌کند. برای نگهداری بلندمدت، خود ساختار را کپی کنید و آدرس compound literal محلی را از بلوک بیرون نبرید.

## فهرست ۲۹ ساختار

هر ردیف به هدر اعلان‌ها و سورس پیاده‌سازی اشاره می‌کند. نام INIT از پیشوند با حروف بزرگ و پسوند `_INIT` ساخته شده است. در ساختارهای تودرتو، برای مقداردهی اولیهٔ ثابت از INIT نوع داخلی استفاده کنید.

| نوع | سازنده | هدر | سورس |
|---|---|---|---|
| `hps_coordinate_t` | `hps_coordinate_make` | `Inc/hps/geometry/coordinate.h` | `Src/hps/geometry/coordinate.c` |
| `hps_size_t` | `hps_size_make` | `Inc/hps/geometry/size.h` | `Src/hps/geometry/size.c` |
| `hps_datetime_t` | `hps_datetime_make` | `Inc/hps/time/hps_datetime_type.h` | `Src/hps/time/hps_datetime.c` |
| `hps_interval_datetime_t` | `hps_interval_datetime_make` | `Inc/hps/time/hps_interval_datetime.h` | `Src/hps/time/hps_interval_datetime.c` |
| `hps_timeout_t` | `hps_timeout_make` | `Inc/hps/time/hps_timeout.h` | `Src/hps/time/hps_timeout.c` |
| `hps_timer_snapshot_t` | `hps_timer_snapshot_make` | `Inc/hps/time/hps_timer_snapshot.h` | `Src/hps/time/hps_timer_snapshot.c` |
| `hps_mempool_stats` | `hps_mempool_stats_make` | `Inc/hps/memory/hps_mempool_stats.h` | `Src/hps/memory/hps_mempool_stats.c` |
| `hps_net_endpoint_t` | `hps_net_endpoint_make` | `Inc/hps/net/hps_net_endpoint.h` | `Src/hps/net/hps_net_endpoint.c` |
| `hps_input_spec_t` | `hps_input_spec_make` | `Inc/hps/ui/hps_input_spec.h` | `Src/hps/ui/hps_input_spec.c` |
| `hps_i18n_language_t` | `hps_i18n_language_make` | `Inc/hps/i18n/hps_i18n.h` | `Src/hps/i18n/hps_i18n_language.c` |
| `iso8583_length_t` | `iso8583_length_make` | `Inc/hps/iso8583/iso8583_length.h` | `Src/hps/iso8583/iso8583_length.c` |
| `iso8583_field_codec_t` | `iso8583_field_codec_make` | `Inc/hps/iso8583/iso8583_field_codec.h` | `Src/hps/iso8583/iso8583_field_codec.c` |
| `iso8583_field_def_t` | `iso8583_field_def_make` | `Inc/hps/iso8583/iso8583_field_def.h` | `Src/hps/iso8583/iso8583_field_def.c` |
| `interval_date_time` | `interval_date_time_make` | `Inc/app/time/interval_date_time.h` | `Src/app/time/interval_date_time.c` |
| `terminal_display_options_t` | `terminal_display_options_make` | `Inc/app/config/terminal_display_options.h` | `Src/app/config/terminal_display_options.c` |
| `terminal_receipts_options_t` | `terminal_receipts_options_make` | `Inc/app/config/terminal_receipts_options.h` | `Src/app/config/terminal_receipts_options.c` |
| `terminal_sales_options_t` | `terminal_sales_options_make` | `Inc/app/config/terminal_sales_options.h` | `Src/app/config/terminal_sales_options.c` |
| `terminal_options_t` | `terminal_options_make` | `Inc/app/config/terminal_options.h` | `Src/app/config/terminal_options.c` |
| `terminal_configuration_server_t` | `terminal_configuration_server_make` | `Inc/app/config/terminal_configuration_server.h` | `Src/app/config/terminal_configuration_server.c` |
| `terminal_tms_server_t` | `terminal_tms_server_make` | `Inc/app/config/terminal_tms_server.h` | `Src/app/config/terminal_tms_server.c` |
| `turning_ratings_setting` | `turning_ratings_setting_make` | `Inc/app/config/turning_ratings_setting.h` | `Src/app/config/turning_ratings_setting.c` |
| `business_setting` | `business_setting_make` | `Inc/app/config/business_setting.h` | `Src/app/config/business_setting.c` |
| `lcd_information` | `lcd_information_make` | `Inc/hal/device/lcd_information.h` | `Src/hal/device/lcd_information.c` |
| `device` | `device_make` | `Inc/hal/device/device.h` | `Src/hal/device/device.c` |
| `Timer` | `timer_make` | `Inc/hal/device/hal_timer.h` | `Src/hal/device/hal_timer.c` |
| `wl_status_t` | `wl_status_make` | `Inc/hal/net/mobile_link.h` | `Src/hal/net/wl_status.c` |
| `net_endpoint_t` | `net_endpoint_make` | `Inc/hal/net/net_endpoint.h` | `Src/hal/net/net_endpoint.c` |
| `pal_terminal_capabilities_t` | `pal_terminal_capabilities_make` | `Inc/pal/device/pal_terminal_capabilities.h` | `Src/pal/monitor/pal_terminal_capabilities.c` |
| `pal_model_features_t` | `pal_model_features_make_from_flags` | `Inc/pal/device/pal_model.h` | `Src/pal/monitor/pal_model.c` |

## قراردادها و تفاوت‌ها

- برای اشاره‌گر تهی، setterهای جدید کاری انجام نمی‌دهند و getterهای جدید مقدار صفر، اشاره‌گر تهی یا ساختار صفر برمی‌گردانند. خطاها و اعتبارسنجی توابع قدیمی مطابق قرارداد قبلی باقی مانده‌اند.
- سازنده‌ها مقدارها را ذخیره می‌کنند. قواعد اعتبار تاریخ، پروتکل و پیکربندی همچنان با توابع اعتبارسنجی همان ماژول بررسی می‌شوند. تغییر مقدار یک کپی از تنظیمات، وضعیت دستگاه یا حافظهٔ دائمی را تغییر نمی‌دهد.
- `hps_size_t` از `size_t` و `hps_coordinate_t` از `uint32_t` استفاده می‌کنند. `screen_get_size` دو `int *` می‌گیرد. برای استفاده از نتیجه، ابتدا مقادیر را در دو متغیر int بخوانید، منفی بودن را بررسی کنید و سپس به size_t تبدیل کنید.
- برای بازهٔ تاریخ برنامه، `interval_date_time_set_start` و `interval_date_time_set_end` امضای قبلی را حفظ کرده‌اند. نسخه‌های `_set_start_value` و `_set_end_value` ساختار کامل تاریخ می‌گیرند. توابع سازگاری تاریخ و پذیرنده از هدرها به فایل‌های سورس منتقل شده‌اند.
- `pal_model_features_make(model)` همچنان ویژگی‌های مدل را استخراج می‌کند. برای تعیین مستقیم چهار پرچم از `pal_model_features_make_from_flags` استفاده کنید.
- `timer_make(timeout, timer_number)` به ترتیب فیلدهای ساختار عمل می‌کند. ترتیب آرگومان‌های `timer_timer(self, timer_number, timeout)` و نام‌های قدیمی `timer_get_time_out` و `timer_set_time_out` حفظ شده‌اند.
- آدرس‌های شبکه و متن زبان به دادهٔ فراخواننده اشاره دارند. فراخواننده باید تا پایان استفاده از ساختار آن داده را معتبر نگه دارد.
- برای دو نمای `hps_bytes_view` و `hps_str_view`، تابع make و setter مشترک داده و طول در سورس قرار گرفته‌اند تا هر آرگومان یک بار ارزیابی شود و طول برای NULL صفر شود. از INIT فقط با محدودهٔ معتبر استفاده کنید.
- `iso8583_mti_make` چهار کاراکتر و قالب را می‌گیرد. `iso8583_mti_set_digit` فقط اندیس ۰ تا ۳ و کاراکترهای '0' تا '9' را می‌پذیرد. از تغییر مستقیم دادهٔ تراکنش در حال ارسال خودداری کنید.
- برای بازه‌های عددی، `HPS_RANGE_DECLARE` در هدر و `HPS_RANGE_IMPLEMENT` در فایل سورس تعریف نوع را کامل می‌کنند. `HPS_RANGE_INIT`، `hps_range_make` و دسترسی به دو سر بازه در تست مقادیر نمونه دارند.
- بافرهای دارای ظرفیت و مالکیت، رکوردهای مالی، رمزها، قفل‌ها، وضعیت زندهٔ تایمر، جدول‌های callback، انواع خصوصی پیاده‌سازی و هدرهای SDK سازنده و setter عمومی جدید نگرفته‌اند. نوع و ترتیب فیلدهای ساختارهای قبلی عوض نشده است.

## آزمون‌های میزبان

از ریشهٔ پروژه در لینوکس با GCC و G++ اجرا کنید.

```sh
sh tests/values/check.sh
sh tests/hps/check_freestanding.sh
sh tests/architecture/check_core.sh
sh tests/architecture/check.sh
sh tests/ui/check_amount.sh
sh tests/run_venon.sh
```

تست اول مقداردهی ثابت و زمان اجرا، تابع و ماکرو، دسترسی اعضا، NULL، ارزیابی یک‌باره، بازه‌ها و تفاوت C89 و C99 را می‌آزماید. تست ونون از شبکه و کارت شبیه‌سازی‌شده استفاده می‌کند. ساخت نهایی ARM با SDK اختصاصی و تست فیزیکی پایانه در این محیط انجام نشده‌اند.

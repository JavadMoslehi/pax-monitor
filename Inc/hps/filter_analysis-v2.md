# تحلیل فیلترها و رد کردن HPS (نسخهٔ ۲)

## فیلترهای اساسی (Governance Layers)

### فیلتر ۱: استانداردهای بین‌المللی

**چه می‌پرسند:**

* آیا با DO-178C (هوافضا)، ISO 26262 (خودرو)، IEC 62304 (پزشکی) سازگار است؟
* آیا ردیابی دوطرفهٔ requirement-to-test و OCV/DO-330 دارد؟
* آیا MC/DC coverage ۱۰۰٪ قابل‌اثبات است؟

**HPS پاس می‌کند:**

* ✅ **HPS-010 تا HPS-014**: شواهد مورد انتظار برای هر استاندارد مشخص است
* ✅ **HPS-050 و HPS-051**: Traceability matrix و تحلیل ایستا اجباری است
* ✅ **HPS-083**: تأیید کد هدف (OCV) و صلاحیت‌سنجی ابزار (DO-330)

**رد کننده فیلتر؟** خیر — اگر requirement قابل ردیابی نباشد، merge نمی‌شود.

---

### فیلتر ۲: Cryptographic Trust

**چه می‌پرسند:**

* آیا کاربر می‌تواند cipher/KDF را انتخاب کند؟
* آیا عملیات محرمانه در سطح کد ماشین هم constant-time است؟
* آیا پاک‌سازی کلید در LTO حذف نمی‌شود؟

**HPS پاس می‌کند:**

* ✅ **HPS-040 و HPS-080**: تحلیل زمان‌بندی، `dudect` و Disassembly Gate روی اسمبلی خروجی
* ✅ **HPS-081**: اثبات حذف نشدن پاک‌سازی امن (`hps_secure_zero`) در باینری نهایی
* ✅ **MANIFESTO اصل ۹**: Cryptographic agility

**رد کننده؟** خیر — به شرط پاس شدن دروازهٔ اسمبلی و LTO در CI.

---

### فیلتر ۳: Memory Safety & ABI Determinism

**چه می‌پرسند:**

* آیا `sizeof(struct)`، تراز و padding کاملاً قطعی است؟
* آیا عمق پشته به‌صورت ایستا اثبات شده است؟
* آیا Rust FFI بدون undefined behavior است؟

**HPS پاس می‌کند:**

* ✅ **HPS-020**: Zero heap allocation
* ✅ **HPS-090 و HPS-091**: `-Werror=padded` و اثبات ایستای پشته با `-fstack-usage`
* ✅ **HPS-072**: تأیید رسمی FFI با Kani و `bindgen`
* ✅ **HPS-053**: ASan + UBSan در CI

**رد کننده؟** خیر — `#pragma GCC poison malloc/free/setjmp` و بودجهٔ ایستای پشته.

---

### فیلتر ۴: Supply Chain & Transparency

**چه می‌پرسند:**

* آیا هسته بدون وابستگی خارجی است؟
* آیا کامپایلر نماد پنهانی تزریق می‌کند؟
* آیا build کاملاً reproducible است؟

**HPS پاس می‌کند:**

* ✅ **HPS-001 و MANIFESTO اصل ۱۴**: هسته کاملاً freestanding با **صفر وابستگی (حتی بدون `libc`)**؛ آداپتورهای خارجی جدا از هسته و در SBOM
* ✅ **HPS-082**: بررسی `nm -u` برای صفر فراخوانی پنهان کامپایلر
* ✅ **MANIFESTO اصل ۱۰**: Reproducible builds از commit امضاشده

**رد کننده؟** خیر — هر نماد حل‌نشده یا وابستگی ثبت‌نشده در CI رد می‌شود.

---

### فیلتر ۵: Fail-Safety & Error Handling

**چه می‌پرسند:**

* آیا رفتار پیش‌فرض امن است؟
* آیا در خطا، مقصد دست‌نخورده می‌ماند؟
* در خطای مرگبار داخلی چه اتفاقی می‌افتد؟

**HPS پاس می‌کند:**

* ✅ **MANIFESTO اصل ۳ و HPS-043**: Fail-secure + تزریق **Fatal Fault Hook** از طریق `hps_context_t` (بدون `abort()` مستقیم)
* ✅ **HPS-021 و HPS-062**: `HPS_NODISCARD` و تضمین بازگشت اتمیک (Strong Rollback)
* ✅ **HPS-064**: انتقال به حالت قفل‌شدهٔ `FAULTED` در نقض ماشین حالت

**رد کننده؟** خیر — مگر اینکه Rollback یا مدیریت خطا ناقص باشد.

---

## فیلترهای سخت‌گیر (Threat Modeling)

### فیلتر ۶: Timing Side-Channel Attacks

**مهاجم فرض:** استخراج کلید با تحلیل زمان‌بندی شبکه، CPU cycle counter یا سوءاستفاده از شاخه‌های تزریقی کامپایلر. **HPS پاس می‌کند:**

* ✅ **HPS-080**: Disassembly Gate + `dudect` در سطوح `-O2/-O3`
* ✅ **HPS-081**: اثبات LTO برای `hps_secure_zero` **رد کننده؟** بله، اگر در اسمبلی خروجی شاخه یا دسترسی حافظهٔ وابسته به راز دیده شود.

---

### فیلتر ۷: Buffer Overflow & Spatial Memory Safety

**مهاجم فرض:** نوشتن خارج از محدوده، format string یا تخریب متادیتای heap. **HPS پاس می‌کند:**

* ✅ **HPS-020 و HPS-030**: Zero heap + اثبات محدوده (ARR30-C)
* ✅ **HPS-070**: اثبات ریاضی نبود دسترسی خارج از محدوده با Frama-C/CBMC
* ✅ **HPS-052 و HPS-054**: آزمون مرزی و فازینگ **رد کننده؟** بله، اگر bounds check یا اثبات رسمی مفقود باشد.

---

### فیلتر ۸: Integer Overflow & Signed Arithmetic

**مهاجم فرض:** سرریز در محاسبهٔ اندازه، مقایسهٔ علامت‌دار یا شیفت UB. **HPS پاس می‌کند:**

* ✅ **HPS-022 و HPS-031**: کنترل صریح محدوده (INT30-C)
* ✅ **HPS-070**: اثبات رسمی نبود سرریز در تمام مسیرها
* ✅ **HPS-053**: UBSan در CI **رد کننده؟** بله، اگر هر عملیات محاسباتی بدون اثبات محدوده باشد.

---

### فیلتر ۹: Use-After-Free & Lifetime Management

**مهاجم فرض:** اشاره‌گر معلق، double-free یا UAF ناشی از race condition. **HPS پاس می‌کند:**

* ✅ **HPS-020 و HPS-034**: Zero heap و نماهای قرضی کوتاه‌عمر
* ✅ **HPS-042**: مالکیت صریح و مستند **رد کننده؟** خیر — عمر داده نزد مالک است، نه allocator.

---

### فیلتر ۱۰: Race Conditions & Synchronization

**مهاجم فرض:** Data race روی وضعیت مشترک، نبود memory barrier یا TOCTOU. **HPS پاس می‌کند:**

* ✅ **HPS-025 و MANIFESTO اصل ۱**: ممنوعیت مطلق Global Mutable State (تنظیمات فقط از طریق `hps_context_t`)
* ✅ **HPS-042 و HPS-061**: SPSC مستند + برچسب‌گذاری اجباری `ISR-Safe` / `Thread-Safe`
* ✅ **HPS-053**: TSan جداگانه در CI **رد کننده؟** بله، اگر وضعیت سراسری یا setter سراسری وجود داشته باشد.

---

### فیلتر ۱۱: Cryptanalysis & Algorithm Weakness

**مهاجم فرض:** الگوریتم منسوخ (DES/MD5/RC4) یا کلید ضعیف. **HPS پاس می‌کند:**

* ✅ **MANIFESTO اصل ۹**: Cryptographic agility و برنامهٔ منسوخ‌سازی
* ✅ **HPS-014**: مستندسازی حداقل قدرت کلید **رد کننده؟** بله، اگر الگوریتم hard-coded یا منسوخ باشد.

---

## فیلترهای اقتصادی و عملیاتی (Business/Operational)

### فیلتر ۱۲: Maintainability & Audit Trail

**HPS پاس می‌کند:**

* ✅ **MANIFESTO اصل ۱۰ و ۴**: Reproducible builds و تاریخچهٔ Git امضاشده
* ✅ **HPS-026**: Deviation register امضاشده و tamper-evident
* ✅ **HPS-050**: Traceability دوطرفه

### فیلتر ۱۳: Performance Predictability

**HPS پاس می‌کند:**

* ✅ **HPS-040 و HPS-055**: دسترسی O(1) و اندازه‌گیری WCET روی هدف
* ✅ **HPS-091**: عمق پشتهٔ کاملاً ایستا و کران‌دار

### فیلتر ۱۴: Certification & Compliance Cost

**HPS پاس می‌کند:**

* ✅ **MANIFESTO اصل ۱۱**: Certifiable-by-design با ماتریس کامل و شواهد خودکار
* ✅ **HPS-083**: پوشش OCV و DO-330

### فیلتر ۱۵: Telemetry & Privacy

**HPS پاس می‌کند:**

* ✅ **MANIFESTO اصل ۱۵**: Opt-in صریح از طریق `hps_context_t` (بدون وضعیت سراسری)
* ✅ **HPS-043**: ممنوعیت ورود دادهٔ حساس به لاگ

---

## فیلترهای فوق‌سخت‌گیرانهٔ نسخهٔ ۲ (Ultra-Strict Gates)

### فیلتر ۱۶: اثبات رسمی و نبود خطای زمان اجرا (Formal Verification)

**چه می‌پرسند:** آیا نبودِ باگ فقط «تست» شده یا به‌صورت «ریاضی اثبات» شده است؟ **HPS پاس می‌کند:**

* ✅ **HPS-070 و HPS-071**: اثبات نبود RTE با Frama-C/CBMC و قراردادهای ACSL در CI
* ✅ **HPS-072**: تأیید رسمی Rust FFI با Kani **رد کننده؟** بله، اگر تابع بحرانی بدون اثبات RTE یا قرارداد ACSL باشد.

---

### فیلتر ۱۷: یکپارچگی کامپایلر و باینری (Compiler & Binary Integrity)

**چه می‌پرسند:** آیا کامپایلر تضمین‌های امنیتی را در بهینه‌سازی خراب کرده یا تابع پنهانی تزریق کرده است؟ **HPS پاس می‌کند:**

* ✅ **HPS-080**: Disassembly Gate برای مسیرهای زمان‌ثابت
* ✅ **HPS-081**: اثبات حذف نشدن `hps_secure_zero` با LTO فعال
* ✅ **HPS-082**: `nm -u` خالی برای کل هسته **رد کننده؟** بله، اگر هر نماد پنهان یا بهینه‌سازی مخرب در باینری دیده شود.

---

### فیلتر ۱۸: مقاومت در برابر تزریق خطا و Bit-Flip (Fault Injection / SEU)

**چه می‌پرسند:** اگر تشعشع یا Glitching یک بیت را برگرداند یا رجیستر را صفر کند، آیا قفل امنیتی باز می‌شود؟ **HPS پاس می‌کند:**

* ✅ **HPS-084**: کدهای وضعیت با فاصلهٔ همینگ بالا (مثل `HPS_OK = 0x5A5A3C3CU`، هرگز `0` یا `1`)
* ✅ **HPS-084**: بررسی مضاعف با منطق مکمل در شاخه‌های حیاتی **رد کننده؟** بله، اگر `0` به معنی موفقیت باشد یا تصمیم حیاتی تک‌شرطی باشد.

---

### فیلتر ۱۹: قطعی‌بودن ABI، Padding و Cross-Endianness

**چه می‌پرسند:** آیا بایت‌های Padding دادهٔ پشته را نشت می‌دهند؟ آیا کد روی Big-Endian و معماری‌های Strict Alignment کار می‌کند؟ **HPS پاس می‌کند:**

* ✅ **HPS-090**: `-Werror=padded` و صفر کردن صریح فیلدهای `reserved`
* ✅ **HPS-092**: اجرای کامل تست‌ها روی QEMU Big-Endian در CI
* ✅ **HPS-093**: آزمون واقعی Strict Alignment **رد کننده؟** بله، اگر Padding پنهان وجود داشته باشد یا تست Big-Endian شکست بخورد.

---

### فیلتر ۲۰: ایمنی وقفه، بازگشت اتمیک و ماشین حالت صریح

**چه می‌پرسند:** آیا تابع در ISR امن است؟ اگر وسط کار خطا رخ دهد، خروجی خراب می‌شود؟ آیا جابه‌جایی آرگومان‌ها ممکن است؟ **HPS پاس می‌کند:**

* ✅ **HPS-061**: برچسب‌گذاری اجباری `ISR-Safe` / `Thread-Safe` / `Reentrant`
* ✅ **HPS-062**: تضمین بازگشت اتمیک (Strong Rollback)
* ✅ **HPS-063 و HPS-064**: Strong Typedefs و ماشین حالت صریح با حالت `FAULTED` **رد کننده؟** بله، اگر برچسب هم‌زمانی یا رفتار ماشین حالت نامشخص باشد.

---

## خلاصهٔ ۲۰ فیلتر

| فیلتر | نوع | HPS رد می‌کند؟ | نقطهٔ شکست اگر miss شود |
| --- | --- | --- | --- |
| **۱. استانداردهای بین‌المللی** | Governance | ✅ | Certification blocked |
| **۲. Cryptographic Trust** | Security | ✅ | Key compromised |
| **۳. Memory Safety** | Safety | ✅ | Undefined behavior → crash |
| **۴. Supply Chain (Freestanding)** | Transparency | ✅ | Backdoor / hidden libc dep |
| **۵. Fail-Safety & Hooks** | Safety | ✅ | Unsafe default / uncontrolled abort |
| **۶. Timing Attacks (ASM)** | Security | ✅ | Key extracted via compiler branch |
| **۷. Buffer Overflow** | Safety | ✅ | ROP chain → code execution |
| **۸. Integer Overflow** | Safety | ✅ | Size bypass → OOB write |
| **۹. Use-After-Free** | Safety | ✅ | Dangling pointer → crash |
| **۱۰. Race & Zero Global State** | Safety | ✅ | Data race → corruption |
| **۱۱. Crypto Weakness** | Security | ✅ | Algorithm broken in future |
| **۱۲. Audit Trail** | Governance | ✅ | Cannot prove what deployed |
| **۱۳. Performance & Stack** | Operational | ✅ | SLA missed / stack overflow |
| **۱۴. Compliance** | Governance | ✅ | Certification rejected |
| **۱۵. Privacy (Context-Scoped)** | Legal | ✅ | PII leaked → liability |
| **۱۶. Formal Verification** | Mathematical | ✅ | Unproven RTE edge-case |
| **۱۷. Binary Integrity** | Low-Level | ✅ | Dead-store elim / hidden symbols |
| **۱۸. Fault Injection / SEU** | Hardware | ✅ | Bit-flip bypasses security check |
| **۱۹. ABI / Padding / Endian** | Portability | ✅ | Stack leak / Big-Endian failure |
| **۲۰. ISR / Rollback / FSM** | Architecture | ✅ | Partial state / ISR deadlock |

---

## نتیجه‌گیری

**HPS نسخهٔ ۲ نه یک کتابخانه، بلکه یک پیمان ریاضی و مهندسی از سطح سورس تا تک‌بیت باینری است.**
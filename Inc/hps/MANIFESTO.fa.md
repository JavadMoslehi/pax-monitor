# منشور HPS — High-Performance & Safety-Critical Framework

**نسخه ۱** | ۲۷ آذر ۱۴۰۵  
**وضعیت:** اصول بنیادی | قابل بازبینی برای هر انتشار

---

## بیانیهٔ اصول

ما HPS را برای سیستم‌های جایی می‌سازیم که هم سرعت و هم ایمنی غیرقابل‌مس‌کن‌اند. سازمان‌های هوافضایی، خودروسازی، پزشکی و دفاعی فقط کدی می‌پذیرند که هزاران ساعت عمل در ارتفاع، جاده یا درون بیمار بدون شکست تحمل کند.

**HPS سختگیرانه است، زیرا پیامد انعطاف‌پذیری سالمندی است.**

---

## سختگیری اساسی (۸ ستون)

### ۱. بدون هیچ تخمین

**اصل:** هر محدوده، هزینه، طول‌عمر و رفتار باید قابل اثبات باشد یا ممنوع.

- متغیرها در compile-time بودجه‌بندی شوند. VLA و recursion بی‌کران ممنوع.
- Heap allocation ممنوع. صرفاً آرنا، پول و بافر ثابت.
- هر حلقه: کران ثابت یا شمارنده صریح یا معیار پیشرفت قابل اثبات.
- بدون global mutable state. دولت باید نزد فراخواننده و قابل بررسی باشد.

**چرا؟** قرار است از شکست غیرمنتظره جلوگیری کنیم. تخمین، ناگاه ریختن است.

---

### ۲. نه ورودی، نه خروجی — قرارداد صریح

**اصل:** API شما باید مثل قرارداد حقوقی باشد. شرط خریدار و فروشنده روشن.

هر تابع باید اعلام کند:

```
پیش‌شرط:  چه چیزی فراخواننده مسئول است (موقعیت معتبر، طول، هم‌ترازی)
پس‌شرط:  چه گارانتی‌ای من می‌دهم (نتیجه، تغییرات، آزادی از عارضه)
خطا:      اگر شرط نقض شود (کد وضعیت، تغییر جزئی یا بدون تغییر)
هزینه:    فضا و زمان (O(...), stack, registers پیش از جریان دنبالهٔ ترجمه)
جانب:     آیا وضعیت تغییر می‌کند؟ (pure، read-only، write-only)
طول‌عمر:  کی می‌توانم منابع دور ریخت؟
```

**نمونه نقض:**

```c
// ❌ ممنوع — قرارداد نامبهم
int hps_process(void *data, int len);
// — data null؟ uninitialized؟ aligned؟
// — len منفی؟ صفر؟ 2 GB؟
// — چه می‌شود اگر نقض شود؟

// ✓ درست — قرارداد واضح
hps_status_t hps_process(
    const hps_byte_view_t data,  // [req] data.ptr != NULL, 0 < data.len < 4GB
    hps_config_t *cfg            // [req] cfg validated by hps_config_validate
);
// [post] buffer state unchanged if status != OK
// [fail] INVALID_ARG if precondition violated, CAPACITY if output > MAX
// [cost] O(data.len), stack <= 32 bytes, no allocation
```

**چرا؟** چون "معمولاً درست کار می‌کند" در حیات یا مرگ کافی نیست.

---

### ۳. Fail-Secure — نه Fail-Open

**اصل:** اگر شک دارید، به جای اینکه خطرناک حدس بزنید، متوقف شوید.

- **خطای تشخیص‌شدهٔ معلوم:** بازگردان کد وضعیت. فراخواننده تصمیم می‌گیرد.
- **خطای تشخیص‌نشده یا ناپیش‌بینی‌شده:** متوقف شوید (trap/abort). بهتر از خاموشی.
- **محدود‌کردن دسترسی:** اگر شک دارم کاربر مجاز است، دسترسی انکار کنم.
- **رمزنگاری:** اگر شک دارم کلید معتبر است، به جای استفادهٔ خطرناک، پاک کنم.

**نمونه:**

```c
// ❌ ممنوع — open-on-error
hps_status_t open_door(hps_keycard_t *card) {
    if (!validate_card(card)) {
        return OK;  // 🔓 خطرناک! درا را باز کنید اگر کارت بد است
    }
    unlock();
    return OK;
}

// ✓ درست — secure-on-error
hps_status_t open_door(hps_keycard_t *card) {
    hps_status_t s = validate_card(card);
    if (s != OK) {
        return s;  // 🔒 درا بسته بماند
    }
    return unlock();
}
```

**چرا؟** تاریخ پر است از نقص‌های ایمنی که از «معقول فرض کردن» متولد شده‌اند.

---

### ۴. شفافیت کامل — بدون سری و پنهان

**اصل:** هر تصمیم، محدوده، توانایی یا محدودیت را مستند کن.

- کد منتشر‌شده source-available.
- هیچ backdoor، ثابت سخت‌کدشدہ یا مسیر مخفی.
- هر divergence از قاعده باید در deviation register ثبت شود با دلیل، خطر، کنترل و آزمون.
- نسخه‌بندی و git history نشان دهد چه کس چه کی تغییر داد.
- Audit trail برای هر تغییر مهم.

**چرا؟** چون blind trust یعنی blind liability.

---

### ۵. زمان ثابت برای داده‌های محرمانه

**اصل:** بدون درجهٔ لیک از طریق timing.

- مقایسهٔ کلید: `hps_const_time_eq()` نه `memcmp()`
- انتخاب رمزنگاری: هیچ شاخهٔ وابسته‌به‌داده
- دسترسی حافظه: pattern یکسان صرف‌نظر از کلید یا پیام

**نمونه:**

```c
// ❌ ممنوع — timing leak
int check_pin(const uint8_t *pin, const uint8_t *expected) {
    for (int i = 0; i < PIN_LEN; i++) {
        if (pin[i] != expected[i]) {
            return 0;  // ⏱️ اگر i==0 fail شود، زمان تقریباً صفر؛ 
                       // اگر i==7، زمان بیشتر است
        }
    }
    return 1;
}

// ✓ درست — constant-time
int check_pin(const uint8_t *pin, const uint8_t *expected) {
    int result = 0;
    for (int i = 0; i < PIN_LEN; i++) {
        result |= pin[i] ^ expected[i];  // همیشه PIN_LEN cycles
    }
    return result == 0;
}
```

**چرا؟** چون مهاجم می‌تواند میکروثانیه را بشمارد.

---

### ۶. آزمون تا نقطهٔ نقض

**اصل:** برای هر حد و تقریب، test case نوشت: صفر، یک، حد دقیق، اضافی یک بایت.

- **Boundary:** length=0, 1, MAX-1, MAX, MAX+1
- **Overlap:** src == dst, src+1 == dst, (پوشش)
- **Alignment:** unaligned، cache-line boundary، page boundary
- **Fuzzing:** 10,000+ random sequences تا crash یا UB
- **Coverage:** 100% MC/DC برای paths مهم

**نمونه:**

```c
// test_buffer_copy.c
void test_zero_length() {
    uint8_t dst[64], src[64];
    hps_status_t s = hps_copy(dst, 64, src, 0);
    assert(s == OK);
    // — چه شد اگر dst==src؟
    // — pointer unchanged؟
}

void test_capacity_boundary() {
    uint8_t dst[32], src[1024];
    hps_status_t s = hps_copy(dst, 32, src, 32);
    assert(s == CAPACITY);  // دقیقاً 32 bytes جا دارم
    
    s = hps_copy(dst, 32, src, 33);
    assert(s == CAPACITY);  // بیش‌تر از ظرفیت
}

void test_self_overlap() {
    uint8_t buf[100];
    // overlapping copy باید predictable باشد
}
```

**چرا؟** چون "معمولاً کار می‌کند" یعنی "در تست نمونه کوچک".

---

### ۷. No Undefined Behavior — Signed For Logic, Unsigned For Bits

**اصل:** undefined behavior بدتر از crash است (crash ۱۰۰ جا واضح است، UB می‌تواند ۶ ماه بعد و ۱۰۰ تست رد کردند بعد از‌ گذشته ظاهر شود).

**قوانین:**

- **Signed overflow:** ممنوع. پیش‌شرط یا wrap-around واضح.
  ```c
  // ❌ ممنوع — signed overflow UB
  int sum = a + b;  // اگر sum > INT_MAX، undefined
  
  // ✓ درست
  if (a > INT_MAX - b) return OVERFLOW;
  int sum = a + b;
  ```

- **Shift:** فقط `>>` و `<<` با مقادیر بدون علامت، تعداد < عرض.
  ```c
  // ❌ ممنوع
  int x = -5 << 2;  // UB!
  
  // ✓ درست
  unsigned x = 5u;
  unsigned y = x << 2u;  // همیشه معتبر
  ```

- **Array indexing:** bounds-check پیش از دسترسی.
  ```c
  if (idx >= len) return INDEX_OUT_OF_BOUNDS;
  uint8_t byte = array[idx];
  ```

- **Pointer arithmetic:** null-check و alignment.

- **Type punning:** ممنوع. استفاده کن `memcpy` یا view ساختار.

**چرا؟** چون compiler بسیار خاصی است و می‌توانید چندین هفته بگذرانید تا "چرا?".

---

### ۸. صادرکنندهٔ تهدید و کنترل لایه‌شده

**اصل:** دفاع layered — اگر یکی شکست، دوباره می‌شمردیم.

- **Layer 0 — Input Validation:** همهٔ ورودی (مخصوصاً network، file، user) checked.
- **Layer 1 — Capability Checks:** permission و authorization.
- **Layer 2 — Resource Limits:** rate limiting، memory budgets، timeout.
- **Layer 3 — Fail-Safe Default:** اگر شک دارم، deny or drop.

**نمونه:**

```c
hps_status_t process_packet(const hps_byte_view_t pkt, hps_session_t *s) {
    // Layer 0: Input validation
    if (pkt.len == 0 || pkt.len > HPS_MAX_PACKET_SIZE) {
        return INVALID_SIZE;
    }
    
    // Layer 1: Session capability
    if (s == NULL || !s->authenticated) {
        return UNAUTHORIZED;
    }
    
    // Layer 2: Rate limit
    if (s->packet_count >= QUOTA_PER_SECOND) {
        return RATE_LIMITED;
    }
    
    // Layer 3: Safe default on suspicious pattern
    if (detect_malformed_header(pkt)) {
        s->packet_count++;  // log and increment but do not process
        return REJECTED;
    }
    
    return process_trusted(pkt, s);
}
```

**چرا؟** چون هیچ یک layer نمی‌تواند ۱۰۰٪ perfect باشد. بقیه می‌شمردند.

---

## سختگیری برتر (۵ ستون تقویت)

### ۹. Cryptographic Agility

**اصل:** فرض نکن که امروزی‌های رمزنگاری سالم باقی می‌مانند. ساختاری برای جایگزینی.

- Algorithm نام‌زد — نه hard-coded.
- KDF، cipher، hash انتخاب‌پذیر at init.
- پیش‌ترجمهٔ versioning برای key derivation.
- Transition plan برای deprecation.

```c
struct hps_crypto_config {
    hps_cipher_id_t cipher;    // AES_256_GCM or CHACHA20_POLY1305
    hps_hash_id_t hash;        // SHA256 or SHA3_256
    hps_kdf_id_t kdf;          // PBKDF2 or Argon2
};
```

**چرا؟** چون Q computers یا نقص یافت‌شده ممکن است قریب‌الوقوع باشد.

---

### ۱۰. Reproducible Builds & Audit Trail

**اصل:** یک commit hash یعنی binary یعنی رفتار، محدودیت نشده.

- Compiler، flags، dependencies ثبت‌شده.
- Build deterministic بدون timestamps.
- Git history immutable (GPG-signed commits).
- Deviation register signed و tamper-evident.

```sh
# verify build reproducibility
sha256sum hps.a
# باید صرف‌نظر از کاربر/زمان/سیستم یکی باشد
```

**چرا؟** چون "من این را منتشر نکردم" باید نامعقول باشد.

---

### ۱۱. Certifiable-by-Design

**اصل:** ساختار از ابتدا برای certification (DO-178C, ISO 26262, IEC 62304).

- Traceability matrix: HPS-NNN → Design → Code → Test.
- MC/DC coverage reports خودکار.
- Deviation log و risk assessment برای هر divergence.
- Configuration management و version control.

```c
// هر function signature باید قابل‌ردیابی باشد
//
// REQ-HPS-032: String copy باید دقیقاً capacity - 1 کپی کند
// DESIGN: hps_cstr_copy(...) reference implementation
// TEST: test_cstr_copy_boundary()
// STATUS: Requirement coverage 100%, MC/DC 100% (target: DO-178C AL-C)
```

**چرا؟** چون "همانطور که ما ادعا می‌کنیم" باید قابل اثبات باشد.

---

### ۱۲. No Silent Failures

**اصل:** هر error channel باید observable باشد.

- Return codes — نه exceptions.
- Status struct — نه magic numbers.
- Logging hook — اختیاری اما standby.
- Metrics export — برای production monitoring.

```c
struct hps_error_handler {
    void (*on_invalid_arg)(const hps_error_t *);
    void (*on_allocation_failure)(size_t requested);
    void (*on_timing_anomaly)(const char *context);
};

void hps_set_error_handler(const struct hps_error_handler *handler);
```

**چرا؟** چون "نمی‌دانم چرا fail شد" یعنی "نمی‌توانم آن را ثابت کنم".

---

### ۱۳. Hardware & Target-Aware

**اصل:** Abstraction is free — but only until it costs. For HPS, cost is crime.

- Cache-line alignment و DMA-safe buffers هنگامی که relevant.
- Core affinity options برای RTOS.
- Memory barrier selection per-target.
- WCET (Worst-Case Execution Time) analysis per-platform.

```c
// hps_platform.h — target-specific
#define HPS_CACHE_LINE_SIZE 64U  // or 32, 128 per CPU
#define HPS_ALIGN_DMA HPS_ALIGNED(64)
#define HPS_MEMORY_BARRIER() __asm__ volatile("dmb" ::: "memory")
```

**چرا؟** چون "معمولاً O(1)" یعنی "؟ اگر میتا طول داده است".

---

### ۱۴. Supply Chain Transparency

**اصل:** Third-party dependency minimal. اگر وجود دارد، رکورد.

- Dependencies listed در SBOM (Software Bill of Materials).
- هر dependency audited برای security و HPS-compliance.
- Vendored یا pinned version.
- SRI hash یا GPG-signed.
- Libc/compiler تنها external.

```
SBOM (HPS v1.0):
- libc (glibc, musl, newlib) — VENDORED per platform
- libm (optional for DSP) — approved only: OpenBLAS, EIGEN
- zlib (optional) — audited, PINNED to v1.2.13
- zero external crypto libraries (all in-tree)
```

**چرا؟** چون supply-chain attack بر dependencies کاربردی‌ترین است.

---

### ۱۵. Telemetry by Explicit Opt-In

**اصل:** تا بدی من می‌دانم چه می‌شود، اما user باید control کند.

- Logging، metrics، remote reporting — همگی optional.
- Telemetry hook اختیاری، نه default.
- No PII، no covert channels.
- User می‌تواند audit logs را خوانده و disable کند.

```c
struct hps_telemetry {
    bool enable_metrics;      // default: false
    bool send_errors_remote;  // default: false
    int max_log_size_mb;      // <= 1 MB per session
};

void hps_set_telemetry(const struct hps_telemetry *cfg);
```

**چرا؟** چون "برای بهتر کردن" نباید "بدون بپرسیدن" معنی داشته باشد.

---

## سختگیری پذیرش (Acceptance Criteria)

کد در اصلی**merge نمی‌شود** مگر:

| معیار | شاهد |
|---|---|
| **Requirement Tracing** | Mapping دوطرفهٔ REQ → Design → Code → Test |
| **MC/DC Coverage** | 100% برای paths مهم (targeting DO-178C) |
| **Static Analysis** | PC-lint Plus یا Coverity، تعیین تکلیف همهٔ هشدار‌ها |
| **Dynamic Testing** | ASan، UBSan، TSan پاس‌شده. Fuzzing ۱۰۰۰۰+ input |
| **Boundary & Error** | صفر، یک، MAX-1، MAX، MAX+1 test، وضعیت تمام شاخه‌ها |
| **Platform Verification** | WCET، memory layout، alignment روی target hardware |
| **Code Review** | دو reviewer independent، checklist passed |
| **Deviation Register** | هر استثنا signed و risk-assessed |
| **Documentation** | API contract، preconditions، postconditions، examples |
| **Reproducible Build** | Same binary from commit hash |

---

## فلسفهٔ نهایی

**HPS نه framework برای همه است.**

اگر:
- 99% سرعت کافی است (نه ۹۹.۹۹۹%)
- Fail-open منطقی است (نه fail-secure)
- Undefined behavior «ناپیش‌بینی‌شده» به معنی acceptable است
- Timing leaks «عملی» نیست
- Audit trail اختیاری است

**... پس از دیگری استفاده کنید.**

---

**HPS برای مواردی است که شکست = death, injury, breach یا bankruptcy.**

اگر یا:
- آسمان پرواز می‌کند
- موتور می‌دود
- پیوند خصوصی
- شبکهٔ هسته

**... و شما می‌خواهید امشب خواب بخور.**

---

## تعهد

ما تعهد می‌کنیم:

1. هرگز **convenience در خطر** را ترجیح ندهیم.
2. **Transparency** را maintenance burden فرض کنیم.
3. **Signed deviations** را خواری عرف کنیم.
4. **Reproducibility** را requirement نه option فرض کنیم.
5. به **hardware** احترام بگذاریم (compile و run، نه abstract away).
6. **Certification** را architecture design کنیم (نه afterwards band-aid).
7. **Developers** را trust کنیم اما **قرارداد** ایجاد کنیم.
8. **Timing** و **semantics** را جدی بگیریم.

---

**HPS: نه معذلت‌خواهی. صرفاً حقایق و اثبات.**


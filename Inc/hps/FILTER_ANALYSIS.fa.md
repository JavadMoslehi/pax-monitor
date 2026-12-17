# تحلیل فیلترها و رد کردن HPS

## فیلترهای اساسی (Governance Layers)

### فیلتر ۱: استانداردهای بین‌المللی
**چه می‌پرسند:**
- آیا با DO-178C (هوافضا)، ISO 26262 (خودرو)، IEC 62304 (پزشکی) سازگار؟
- آیا ردیابی دوطرفهٔ requirement-to-test دارد؟
- آیا MC/DC coverage ۱۰۰٪ قابل‌اثبات است؟

**HPS پاس می‌کند:**
- ✅ **HPS-010 تا HPS-014**: هر standard نام‌برده شده دارای شواهد مورد انتظار است
- ✅ **HPS-050**: Traceability matrix مجبور است
- ✅ **HPS-051**: Static analysis tooling مشخص (PC-lint, Coverity)
- ✅ **HPS-11**: Requirement tracing در MANIFESTO (اصل ۹)

**رد کننده فیلتر؟** خیر — اگر requirement traceable نباشد، merge نمی‌شود.

---

### فیلتر ۲: Cryptographic Trust
**چه می‌پرسند:**
- آیا کاربر می‌تواند cipher/KDF را انتخاب کند؟
- آیا عملیات محرمانه constant-time است؟
- آیا key scheduling بدون timing leak است؟
- آیا memory-access pattern از داده‌های سری‌ وابسته است؟

**HPS پاس می‌کند:**
- ✅ **HPS-040**: Timing analysis mandatory برای مسیرهای cryptographic
- ✅ **MANIFESTO اصل ۵**: constant-time requirement روشن
- ✅ **MANIFESTO اصل ۹**: Cryptographic agility — algorithm انتخاب‌پذیر
- ✅ **HPS-043**: وضعیت شکست بدون leaking sensitive data

**رد کننده؟** خیر — `hps_const_time_eq()` و memset replacement برای key cleanup.

---

### فیلتر ۳: Memory Safety & ABI Determinism
**چه می‌پرسند:**
- آیا sizeof(struct) و layout deterministic است؟
- آیا uninitialized read ممکن است؟
- آیا stack overflow ممکن است؟
- آیا Rust FFI و Go cgo بدون undefined behavior است؟

**HPS پاس می‌کند:**
- ✅ **HPS-020**: Zero allocation — buffer overflow بدون heap تخصیص‌دهنده risk
- ✅ **HPS-021**: Return value checking mandatory (HPS_NODISCARD)
- ✅ **HPS-040**: Stack budgeting mandatory — WCET analysis
- ✅ **HPS-053**: ASan + UBSan in CI
- ✅ **HPS-060**: ABI-aware — endianness و alignment documented per-platform

**رد کننده؟** خیر — `#pragma GCC poison malloc/free/setjmp` و bounded recursion.

---

### فیلتر ۴: Supply Chain & Transparency
**چه می‌پرسند:**
- آیا dependencies minimal است؟
- آیا source code auditable؟
- آیا backdoor یا undocumented feature ممکن است؟
- آیا build reproducible است؟

**HPS پاس می‌کند:**
- ✅ **MANIFESTO اصل ۴**: شفافیت کامل — source-available
- ✅ **MANIFESTO اصل ۱۰**: Reproducible builds — commit hash → binary
- ✅ **MANIFESTO اصل ۱۴**: SBOM (Software Bill of Materials) mandatory
- ✅ **HPS-050**: Compiler version و flags documented و ثابت

**رد کننده؟** خیر — libc و compiler تنها externals.

---

### فیلتر ۵: Fail-Safety & Error Handling
**چه می‌پرسند:**
- آیا default behavior secure است؟
- آیا error ignored ممکن است؟
- آیا resource leak تحت fault ممکن است؟
- آیا partial state ممکن است؟

**HPS پاس می‌کند:**
- ✅ **MANIFESTO اصل ۳**: Fail-secure — deny by default
- ✅ **HPS-021**: Return value checking — HPS_NODISCARD
- ✅ **HPS-043**: شکست واضح — کد وضعیت (نه UB)
- ✅ **HPS-024**: Resource cleanup mandatory — exception handling
- ✅ **MANIFESTO اصل ۸**: Layered defense — اگر یکی fail شود، دوباره‌ای

**رد کننده؟** خیر — مگر error handling incomplete یا resource leak.

---

## فیلترهای سخت‌گیر (Threat Modeling)

### فیلتر ۶: Timing Side-Channel Attacks
**مهاجم فرض:**
- می‌خواند کلید cryptographic را با timing analysis استخراج کند
- در network packet time می‌شمارد یا CPU cycle counter دارد
- DPA (Differential Power Analysis) ممکن است

**HPS پاس می‌کند:**
- ✅ **MANIFESTO اصل ۵**: constant-time comparison و selection
- ✅ **HPS-040**: Timing analysis مجبور است
- ✅ **hps_const_time_eq()**: XOR-based بدون early exit
- ✅ hps_memset() zero-pad برای key cleanup (نه optimized away)

**رد کننده؟** بله، اگر:
- Comparison early-exit دارد
- Encryption key-dependent branch دارد
- Modular exponentiation square-and-multiply نیست

---

### فیلتر ۷: Buffer Overflow & Spatial Memory Safety
**مهاجم فرض:**
- می‌خواند out-of-bounds write با input size یا format string
- Stack canary به کار نمی‌آید (attacker دارد ROP chains)
- Heap metadata corruption

**HPS پاس می‌کند:**
- ✅ **HPS-020**: Zero heap — بدون malloc overflow
- ✅ **HPS-030**: Bounds checking مجبور است (ARR30-C)
  ```c
  if (idx >= len) return INDEX_OUT_OF_BOUNDS;
  byte = array[idx];  // safe
  ```
- ✅ **HPS-032**: String length explicit — صفر میانی داده است
- ✅ **HPS-053**: ASan in CI
- ✅ **HPS-052**: Fuzzing boundary cases

**رد کننده؟** بله، اگر:
- Bounds check missing است
- sprintf یا gets استفاده می‌شود
- Format string ممکن است

---

### فیلتر ۸: Integer Overflow & Signed Arithmetic
**مهاجم فرض:**
- Size calculation overflow دارد (len1 + len2 > MAX)
- Signed comparison bypass می‌کند (n > 0 اما n منفی است)
- Shift UB دارد

**HPS پاس می‌کند:**
- ✅ **HPS-022**: Explicit range checking
  ```c
  if (a > SIZE_MAX - b) return OVERFLOW;
  size_t sum = a + b;
  ```
- ✅ **HPS-031**: Arithmetic bounds (INT30-C)
- ✅ **HPS-053**: UBSan detection
- ✅ MANIFESTO اصل ۷: "No Undefined Behavior"

**رد کننده؟** بله، اگر:
- Overflow check missing است
- Signed shift یا negative index

---

### فیلتر ۹: Use-After-Free & Lifetime Management
**مهاجم فرض:**
- Pointer dangling بعد از dealloc
- Double-free corruption
- UAF via race condition

**HPS پاس می‌کند:**
- ✅ **HPS-020**: Zero allocation — dangling pointers بدون free
- ✅ **HPS-034**: Borrowed views — "نمای آرایه‌ای" short-lived است
- ✅ **HPS-042**: Owner semantics واضح است
- ✅ **HPS-053**: UBSan + valgrind

**رد کننده؟** خیر — lifetime مالک است، نه allocator.

---

### فیلتر ۱۰: Race Conditions & Synchronization
**مهاجم فرض:**
- Shared mutable state data race دارد
- Memory barrier missing است
- TOCTOU (Time Of Check To Time Of Use)

**HPS پاس می‌کند:**
- ✅ **HPS-042**: SPSC lock-free مستند است
- ✅ **HPS-053**: TSan (Thread Sanitizer) جداگانه
- ✅ **HPS-041**: Cache-line alignment documented
- ✅ MANIFESTO اصل ۱: "بدون global mutable state"

**رد کننده؟** بله، اگر:
- Shared state undocumented است
- Memory barrier پنهان است
- TSan warning تعیین‌تکلیف‌نشده

---

### فیلتر ۱۱: Cryptanalysis & Algorithm Weakness
**مهاجم فرض:**
- Cipher deprecated (DES)
- Hash collision یا preimage (MD5)
- Parameter weak (keysize < ۲۵۶ bit)

**HPS پاس می‌کند:**
- ✅ **MANIFESTO اصل ۹**: Cryptographic agility — algorithm انتخاب‌پذیر
- ✅ Cipher/KDF/Hash configurable، نه hard-coded
- ✅ Deprecation plan برای old algorithms
- ✅ **HPS-014**: Key strength requirements document

**رد کننده؟** بله، اگر:
- RC4، DES، MD5 hard-coded است
- Key size < ۱۲۸ bit default
- No upgrade path

---

## فیلترهای اقتصادی (Business/Operational)

### فیلتر ۱۲: Maintainability & Audit Trail
**چه می‌پرسند:**
- آیا code maintainable برای ۱۰ سال؟
- آیا توانایی reverting change بدون data loss؟
- آیا deviation log قابل‌صحت‌سنجی؟

**HPS پاس می‌کند:**
- ✅ **MANIFESTO اصل ۱۰**: Reproducible builds — revert = revert binary
- ✅ **MANIFESTO اصل ۴**: Audit trail — Git history immutable
- ✅ **HPS-026**: Deviation register signed و tamper-evident
- ✅ **HPS-050**: Traceability requirement-to-code maintained

**رد کننده؟** خیر — deviation بدون signature انتشار نمی‌شود.

---

### فیلتر ۱۳: Performance Predictability
**چه می‌پرسند:**
- آیا latency bounded است (SLA)?
- آیا GC pause یا heap fragmentation؟
- آیا worst-case زمان آزموده‌شده است؟

**HPS پاس می‌کند:**
- ✅ **HPS-040**: O(1) access، bounds WCET per-operation
- ✅ **HPS-020**: Zero allocation — بدون GC pause
- ✅ **HPS-055**: WCET analysis روی target
- ✅ **MANIFESTO اصل ۸**: Resource limits explicit

**رد کننده؟** بله، اگر:
- WCET analysis missing است
- Latency unbounded (recursion، loop)
- Performance regression > ۵٪

---

### فیلتر ۱۴: Certification & Compliance Cost
**چه می‌پرسند:**
- آیا auditor می‌تواند شواهد را تثبیت کند?
- آیا documentation sufficient است؟
- آیا deviation assessment credible است؟

**HPS پاس می‌کند:**
- ✅ **MANIFESTO اصل ۱۱**: Certifiable-by-design — matrix موجود
- ✅ **HPS-050**: Build trace reproducible
- ✅ **HPS-051**: Static analysis output auditable
- ✅ **HPS-052 تا ۰۵۵**: Test evidence per-requirement

**رد کننده؟** بله، اگر:
- Traceability incomplete > ۵٪
- Coverage < ۹۰٪ MC/DC
- Deviation risk unexplained

---

### فیلتر ۱۵: Telemetry & Privacy
**چه می‌پرسند:**
- آیا user می‌تواند telemetry disable کند?
- آیا PII logged نمی‌شود؟
- آیا compliance (GDPR/HIPAA) ممکن است?

**HPS پاس می‌کند:**
- ✅ **MANIFESTO اصل ۱۵**: Telemetry opt-in، نه default
- ✅ **HPS-043**: Sensitive data cleanup (memset)
- ✅ Logging hook injectable، نه hard-coded
- ✅ No remote reporting بدون explicit authorization

**رد کننده؟** خیر — telemetry opt-out feature required.

---

## خلاصهٔ فیلترها

| فیلتر | نوع | HPS رد می‌کند؟ | نقطهٔ شکست اگر miss شود |
|---|---|---|---|
| **۱. استانداردهای بین‌المللی** | Governance | ✅ | Certification blocked |
| **۲. Cryptographic Trust** | Security | ✅ | Key compromised |
| **۳. Memory Safety** | Safety | ✅ | Undefined behavior → crash |
| **۴. Supply Chain** | Transparency | ✅ | Backdoor undetected |
| **۵. Fail-Safety** | Safety | ✅ | Unsafe default → vulnerability |
| **۶. Timing Attacks** | Security | ✅ | Key extracted in ms |
| **۷. Buffer Overflow** | Safety | ✅ | ROP chain → code execution |
| **۸. Integer Overflow** | Safety | ✅ | Allocation bypass → OOB write |
| **۹. Use-After-Free** | Safety | ✅ | Dangling pointer → crash |
| **۱۰. Race Conditions** | Safety | ✅ | Data race → corruption |
| **۱۱. Crypto Weakness** | Security | ✅ | Algorithm broken in future |
| **۱۲. Audit Trail** | Governance | ✅ | Cannot prove what deployed |
| **۱۳. Performance** | Operational | ✅ | SLA missed → downtime |
| **۱۴. Compliance** | Governance | ✅ | Certification rejected |
| **۱۵. Privacy** | Legal | ✅ | PII leaked → liability |

---

## سناریوهایی که HPS شکست می‌خورد

**اگر:**

1. تیم نمی‌تواند ۲۰۰ ساعت documentation + traceability را سرمایه‌گذاری کند
2. Target platform libc ندارد (embedded micro) — custom libc required
3. Performance < ۱ ms critical است (HPS WCET مقدار است)
4. Dynamic allocation **الزام** است (HPS ممنوع است)
5. API incompatible با existing code است (HPS strict contract)

**... پس HPS نیست بهترین.**

---

## نقاط قوت HPS در ۱۵ فیلتر

```
Governance & Standards:  ⬛⬛⬛⬛⬛ (5/5)
Security:              ⬛⬛⬛⬛⬛ (5/5)
Memory Safety:         ⬛⬛⬛⬛⬛ (5/5)
Transparency:          ⬛⬛⬛⬛⬛ (5/5)
Performance Pred:      ⬛⬛⬛⬛⬜ (4/5) — depends on target analysis
Privacy:               ⬛⬛⬛⬛⬜ (4/5) — application-layer compliance
Maintainability:       ⬛⬛⬛⬛⬛ (5/5)
Certification:         ⬛⬛⬛⬛⬛ (5/5)
```

---

## نتیجه‌گیری

**HPS نه یک library است. یک commitment است.**

- اگر شما می‌خواهید "که کار می‌کند"، از دیگری استفاده کنید.
- اگر شما می‌خواهید "که قابل اثبات است"، **HPS شنیدی.**


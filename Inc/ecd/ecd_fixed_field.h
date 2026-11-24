#ifndef ECD_FIXED_FIELD_H
#define ECD_FIXED_FIELD_H

/*
 * Fixed-size field declarations with compile-time length checks.
 * Works in C89/GNU89, C99, C11 and C++.
 */

/* ---- static assert --------------------------------------------------- */
/* Real static_assert where available, negative-array-size fallback otherwise. */
#if defined(__cplusplus) && (__cplusplus >= 201103L)
#  define ECD_STATIC_ASSERT(name_, cond_) static_assert((cond_), #name_)
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
#  define ECD_STATIC_ASSERT(name_, cond_) _Static_assert((cond_), #name_)
#else
#  define ECD_STATIC_ASSERT(name_, cond_) \
       typedef char ecd_static_assert_##name_[(cond_) ? 1 : -1]
#endif

/* ---- limits (override with -D if a project needs more) --------------- */
#ifndef ECD_CSTR_MAX_LEN
#  define ECD_CSTR_MAX_LEN     1023   /* longest text field, without NUL */
#endif
#ifndef ECD_ARRAY_MAX_ELEMS
#  define ECD_ARRAY_MAX_ELEMS  4096   /* largest fixed array, in elements */
#endif

/*
 * Buffer capacity for a string of len_ characters plus the terminating NUL.
 * Plain int arithmetic on purpose: sizeof('\0') is sizeof(int) in C.
 */
#define ECD_CSTR_CAP(len_) ((len_) + 1)

/*
 * Evaluates to len_ itself, but fails to compile unless
 *     0 < len_ <= max_   and   len_ is an integer constant expression.
 * sizeof(char[-1]) is an error, so a bad length stops the build. In the
 * compiler output look for "size of array is negative" (or "variably
 * modified ... at file scope / in struct") on the line using the macro.
 */
#define ECD_CT_CHECK_(cond_)  (sizeof(char[(cond_) ? 1 : -1]))
#define ECD_CHECKED_LEN_(len_, max_) \
    ((len_) + 0u * ECD_CT_CHECK_(((len_) > 0) && ((len_) <= (max_))))

/* ---- declarations (use them like a member declaration, with ';') ----- */

/* char name_[length_ + 1], length_ = max characters without NUL */
#define ECD_CSTR_FIXED_DEFINE(name_, length_) \
    char name_[ECD_CSTR_CAP(ECD_CHECKED_LEN_(length_, ECD_CSTR_MAX_LEN))]

/* type_ name_[length_], length_ = number of elements (binary data, etc.) */
#define ECD_ARRAY_FIXED_DEFINE(type_, name_, length_) \
    type_ name_[ECD_CHECKED_LEN_(length_, ECD_ARRAY_MAX_ELEMS)]

#endif /* ECD_FIXED_FIELD_H */

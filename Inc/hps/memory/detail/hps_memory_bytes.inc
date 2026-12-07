/* Shared definitions for the C object and the header-inline profile. */
HPS_MEMORY_LINKAGE_ void *hps_memset(void *dst, int c, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    unsigned char val = (unsigned char)c;
    size_t i;
    if (!d) {
        return dst;
    }
    for (i = 0u; i < n; ++i) {
        d[i] = val;
    }
    return dst;
}

HPS_MEMORY_LINKAGE_ void *hps_memcpy(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    size_t i;
    if (!d || !s || d == s) {
        return dst;
    }
    for (i = 0u; i < n; ++i) {
        d[i] = s[i];
    }
    return dst;
}

HPS_MEMORY_LINKAGE_ void *hps_memmove(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    size_t i;
    if (!d || !s || d == s || n == 0u) {
        return dst;
    }
    if ((uintptr_t)d - (uintptr_t)s >= n) {
        for (i = 0u; i < n; ++i) {
            d[i] = s[i];
        }
    } else {
        for (i = n; i > 0u; --i) {
            d[i - 1u] = s[i - 1u];
        }
    }
    return dst;
}

HPS_MEMORY_LINKAGE_ int hps_memcmp(const void *lhs, const void *rhs, size_t n) {
    const unsigned char *a = (const unsigned char *)lhs;
    const unsigned char *b = (const unsigned char *)rhs;
    size_t i;
    if (a == b || n == 0u) {
        return 0;
    }
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    for (i = 0u; i < n; ++i) {
        if (a[i] != b[i]) {
            return (int)a[i] - (int)b[i];
        }
    }
    return 0;
}

HPS_MEMORY_LINKAGE_ void hps_secure_zero(void *ptr, size_t len) {
    volatile unsigned char *p = (volatile unsigned char *)ptr;
    if (!p) return;
    while (len-- > 0u) {
        *p++ = 0u;
    }
}

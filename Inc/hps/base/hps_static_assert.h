#ifndef HPS_BASE_STATIC_ASSERT_H
#define HPS_BASE_STATIC_ASSERT_H

/* name_ is a unique identifier in its scope; condition_ is a constant expression. */
#if (defined(__cplusplus) && __cplusplus >= 201103L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
# define HPS_STATIC_ASSERT(name_, condition_) static_assert((condition_), #name_)
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
# define HPS_STATIC_ASSERT(name_, condition_) _Static_assert((condition_), #name_)
#else
# define HPS_STATIC_ASSERT(name_, condition_) \
    typedef char hps_static_assert_##name_[(condition_) ? 1 : -1]; \
    enum { hps_static_assert_size_##name_ = sizeof(hps_static_assert_##name_) }
#endif

#endif /* HPS_BASE_STATIC_ASSERT_H */

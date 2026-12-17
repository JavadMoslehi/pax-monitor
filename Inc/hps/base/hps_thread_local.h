#ifndef HPS_THREAD_LOCAL_H
#define HPS_THREAD_LOCAL_H
/* Compiler storage class for legacy two-step logging. Bare-metal single-owner
 * targets need no TLS. Threaded C89 builds must supply a supported spelling. */
#ifndef HPS_THREAD_LOCAL
# if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L) && defined(__STDC_HOSTED__) && __STDC_HOSTED__
#  define HPS_THREAD_LOCAL _Thread_local
# elif defined(HPS_THREADED)
#  error Define HPS_THREAD_LOCAL for the threaded target
# else
#  define HPS_THREAD_LOCAL
# endif
#endif
#endif

#ifndef HPS_BASE_HPS_BOOL_TYPE_H
#define HPS_BASE_HPS_BOOL_TYPE_H

#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
  /* C++ and C23 provide bool, true and false. */
#elif !defined(__bool_true_false_are_defined) && !defined(bool)
#  if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
     /* _Bool is a built-in C99 keyword (avoids missing/broken SDK <stdbool.h>) */
#    define bool  _Bool
#    define true  1
#    define false 0
#    define __bool_true_false_are_defined 1
#  elif defined(_MSC_VER)
#    include <stdbool.h>
#  else
     typedef unsigned char bool;
#    define true  ((bool)1)
#    define false ((bool)0)
#    define __bool_true_false_are_defined 1
#  endif
#endif

#endif /* HPS_BASE_HPS_BOOL_TYPE_H */

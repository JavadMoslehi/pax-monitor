/* SPDX-License-Identifier: AGPL-3.0-or-later */
#ifndef HPS_CONTAINER_TRAITS_H
#define HPS_CONTAINER_TRAITS_H

#include "hps/base/hps_base.h"

/* A macro generator emits more inline functions than a particular call site
 * uses. Clang treats unused static-inline functions as warnings under -Werror;
 * annotate generated functions without relying on consumers' compiler flags. */
#if defined(__clang__) || defined(__GNUC__)
# define HPS_CONTAINER_INLINE static hps_inline __attribute__((__unused__))
#else
# define HPS_CONTAINER_INLINE static hps_inline
#endif

#if defined(__cplusplus)
# define HPS_CONTAINER_ZERO_INIT {}
#else
# define HPS_CONTAINER_ZERO_INIT {0}
#endif

#endif /* HPS_CONTAINER_TRAITS_H */

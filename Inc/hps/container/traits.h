/* SPDX-License-Identifier: AGPL-3.0-or-later */
#ifndef HPS_CONTAINER_TRAITS_H
#define HPS_CONTAINER_TRAITS_H

#include "hps/base/hps_common.h"

/* A macro generator emits more inline functions than a particular call site
 * uses. Clang treats unused static-inline functions as warnings under -Werror;
 * annotate generated functions without relying on consumers' compiler flags. */
#if defined(__clang__) || defined(__GNUC__)
# define HPS_CONTAINER_UNUSED __attribute__((__unused__))
#else
# define HPS_CONTAINER_UNUSED
#endif

#if defined(__cplusplus)
# define HPS_CONTAINER_ZERO_INIT {}
#else
# define HPS_CONTAINER_ZERO_INIT {0}
#endif

/* Common helpers for container types whose generators already name the type. */
#define hps_container_field(name_, container_type_) \
    container_type_ name_

#define hps_container_define(name_, container_type_) \
    hps_container_field(name_, container_type_) = HPS_ZERO_INIT_

#define hps_container_define_ex(linkage_, name_, container_type_) \
    linkage_ hps_container_define(name_, container_type_)

#endif /* HPS_CONTAINER_TRAITS_H */

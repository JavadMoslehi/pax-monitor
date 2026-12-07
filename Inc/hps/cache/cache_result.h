/*  */
/* Created by j-moslehi on 20.10.26. */
/*  */

#ifndef OPEN5GS_CACHE_RESULT_H
#define OPEN5GS_CACHE_RESULT_H


#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    HPS_CACHE_OK = 0,
    HPS_CACHE_NOT_FOUND,
    HPS_CACHE_BUFFER_TOO_SMALL,
    HPS_CACHE_INVALID_ARGUMENT,
    HPS_CACHE_NO_MEMORY,
    HPS_CACHE_INTERNAL_ERROR
} hps_cache_result_t;

#define HPS_CACHE_RESULT_ITEMS(item)                   \
    item(HPS_CACHE_OK, "OK")              \
    item(HPS_CACHE_NOT_FOUND, "Error: Not found")    \
    item(HPS_CACHE_BUFFER_TOO_SMALL, "Error: Buffer too small") \
    item(HPS_CACHE_INVALID_ARGUMENT, "Error: invalid argument")              \
    item(HPS_CACHE_NO_MEMORY, "Error: memory allocation failed")    \
    item(HPS_CACHE_INTERNAL_ERROR, "Error: internal error")

HPS_ENUM_DECLARE(
    hps_cache_result_t,
    hps_cache_result,
    HPS_CACHE_RESULT_ITEMS);


#ifdef __cplusplus
}
#endif


#endif /* OPEN5GS_CACHE_RESULT_H */

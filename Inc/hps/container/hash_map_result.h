/*  */
/* Created by j-moslehi on 20.10.26. */
/*  */

#ifndef OPEN5GS_HASH_MAP_RESULT_H
#define OPEN5GS_HASH_MAP_RESULT_H


#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hps_hash_map_result_e {
    HPS_HASH_MAP_RESULT_OK = 0,
    HPS_HASH_MAP_RESULT_NOT_FOUND,
    HPS_HASH_MAP_RESULT_BUFFER_TOO_SMALL,
    HPS_HASH_MAP_RESULT_INVALID_ARGUMENT,
    HPS_HASH_MAP_RESULT_NO_MEMORY
} hps_hash_map_result_t;



#define HPS_HASH_MAP_RESULT_ITEMS(item)                   \
        item(HPS_HASH_MAP_RESULT_OK, "OK")              \
        item(HPS_HASH_MAP_RESULT_NOT_FOUND, "Error: Not found")    \
        item(HPS_HASH_MAP_RESULT_BUFFER_TOO_SMALL, "Error: Buffer too small") \
        item(HPS_HASH_MAP_RESULT_INVALID_ARGUMENT, "Error: invalid argument")              \
        item(HPS_HASH_MAP_RESULT_NO_MEMORY, "Error: memory allocation failed")

HPS_ENUM_DECLARE(
    hps_hash_map_result_t,
    hps_hash_map_result,
    HPS_HASH_MAP_RESULT_ITEMS);





#ifdef __cplusplus
}
#endif




#endif /* OPEN5GS_HASH_MAP_RESULT_H */

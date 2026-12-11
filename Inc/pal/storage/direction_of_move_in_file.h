#ifndef PAL_DIRECTION_OF_MOVE_IN_FILE_H
#define PAL_DIRECTION_OF_MOVE_IN_FILE_H

#include "hps/enum/traits.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    DIRECTION_OF_MOVE_IN_FILE_BACKWARD = -1,
    DIRECTION_OF_MOVE_IN_FILE_STOP     = 0,
    DIRECTION_OF_MOVE_IN_FILE_FORWARD  = +1
} direction_of_move_in_file;

#define DIRECTION_OF_MOVE_IN_FILE_ITEMS(item_) \
    item_(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, "DIRECTION_OF_MOVE_IN_FILE_BACKWARD") \
    item_(DIRECTION_OF_MOVE_IN_FILE_STOP, "DIRECTION_OF_MOVE_IN_FILE_STOP") \
    item_(DIRECTION_OF_MOVE_IN_FILE_FORWARD, "DIRECTION_OF_MOVE_IN_FILE_FORWARD")

HPS_ENUM_DECLARE(direction_of_move_in_file, direction_of_move_in_file, DIRECTION_OF_MOVE_IN_FILE_ITEMS);

#ifdef __cplusplus
}
#endif

#endif /* PAL_DIRECTION_OF_MOVE_IN_FILE_H */

#ifndef ECD_CORE_TYPES_H
#define ECD_CORE_TYPES_H

#include <stddef.h>
#include <stdbool.h>


typedef unsigned char  ecd_u8_t;
typedef unsigned short ecd_u16_t;
typedef unsigned int   ecd_u32_t;


/* Compile-time size verification */
typedef char ecd_assert_u8_is_1[(sizeof(ecd_u8_t) == 1) ? 1 : -1];
typedef char ecd_assert_u16_is_2[(sizeof(ecd_u16_t) == 2) ? 1 : -1];
typedef char ecd_assert_u32_is_4[(sizeof(ecd_u32_t) == 4) ? 1 : -1];

#endif /* ECD_CORE_TYPES_H */

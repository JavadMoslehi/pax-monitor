#ifndef _PRIMITIVE_TYPES_H
#define _PRIMITIVE_TYPES_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_macros.h"

#ifndef ARRAY_LENGTH
#define ARRAY_LENGTH(array_) HPS_COUNT_OF(array_)
#endif

#define BCD_TO_INTEGER(binaryCodeDigit) ((((binaryCodeDigit) >> 4) & 0x0F) * 10 + ((binaryCodeDigit) & 0x0F))

#ifdef NULL
#  undef NULL

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef NULL
#  define NULL (0)

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif

#ifndef NUL
#  define NUL  0x00

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef SOH
#  define SOH  0x01

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef STX
#  define STX  0x02

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef ETX
#  define ETX  0x03

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef EOT
#  define EOT  0x04

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef ENQ
#  define ENQ  0x05

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef ACK
#  define ACK  0x06

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef BEL
#  define BEL  0x07

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef BS
#  define BS   0x08

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef _HT
#  define _HT  0x09

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef LF
#  define LF   0x0A

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef VT
#  define VT   0x0B

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef FF
#  define FF   0x0C

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef CR
#  define CR   0x0D

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef SO
#  define SO   0x0E

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef SI
#  define SI   0x0F

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef DLE
#  define DLE  0x10

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef DC1
#  define DC1  0x11

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef DC2
#  define DC2  0x12

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef DC3
#  define DC3  0x13

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef DC4
#  define DC4  0x14

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef NAK
#  define NAK  0x15

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef SYN
#  define SYN  0x16

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef ETB
#  define ETB  0x17

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef CAN
#  define CAN  0x18

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef EM
#  define EM   0x19

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef SUB
#  define SUB  0x1A

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef ESC
#  define ESC  0x1B

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef FS
#  define FS   0x1C

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef GS
#  define GS   0x1D

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef RS
#  define RS   0x1E

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif
#ifndef US
#  define US   0x1F

#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif

#define _MAXRTRYCNT_       3


#ifndef SUCCESSFULL
#define SUCCESSFULL 0
#endif
#ifndef FAIL
#define FAIL -1
#endif

#endif /* _PRIMITIVE_TYPES_H */

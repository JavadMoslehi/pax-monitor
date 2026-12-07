#ifndef HPS_BASE_BYTE_H
#define HPS_BASE_BYTE_H

/* The POS data formats require octets. This check also works in ISO C89. */
#define HPS_CHAR_BIT 8
typedef char hps_requires_eight_bit_bytes[((unsigned char)-1 == 255u) ? 1 : -1];

#endif /* HPS_BASE_BYTE_H */

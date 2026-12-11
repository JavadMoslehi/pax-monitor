#ifndef DES_BLOCK_H
#define DES_BLOCK_H

#include "hps/base/hps_bool.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DES_BLOCK_BYTES 8u
#define DES_LEGACY_MAC_KEY_BYTES 16u

/* Binary DES for existing payment protocols. In-place blocks are supported. */
void des_encrypt_block(uint8_t dst[DES_BLOCK_BYTES],
                       const uint8_t src[DES_BLOCK_BYTES],
                       const uint8_t key[DES_BLOCK_BYTES]);
void des_decrypt_block(uint8_t dst[DES_BLOCK_BYTES],
                       const uint8_t src[DES_BLOCK_BYTES],
                       const uint8_t key[DES_BLOCK_BYTES]);

/* PAX Monitor/ECD legacy MAC. At least one data block is required. The
 * established zero padding and last-block treatment are part of the profile. */
bool des_calculate_legacy_mac(uint8_t mac[DES_BLOCK_BYTES], const uint8_t *data,
                              size_t length, const uint8_t key[DES_LEGACY_MAC_KEY_BYTES]);

#ifdef __cplusplus
}
#endif

#endif /* DES_BLOCK_H */

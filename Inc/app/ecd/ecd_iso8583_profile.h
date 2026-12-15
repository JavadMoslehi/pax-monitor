#ifndef ECD_ISO8583_PROFILE_H
#define ECD_ISO8583_PROFILE_H

#include "hps/iso8583/iso8583_profile.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const iso8583_field_def_t ECD_SWITCH_FIELD_DEFS[];
extern const size_t ECD_SWITCH_FIELD_DEFS_COUNT;
extern const iso8583_profile_t ecd_iso8583_request_profile;
extern const iso8583_profile_t ecd_iso8583_response_profile;
extern const iso8583_profile_t ecd_zero_pad_response_profile;

#ifdef __cplusplus
}
#endif

#endif /* ECD_ISO8583_PROFILE_H */

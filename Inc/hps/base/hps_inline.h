//
// Created by j-moslehi on 17.10.26.
//

#ifndef OPEN5GS_HPS_INLINE_H
#define OPEN5GS_HPS_INLINE_H

#ifndef hps_inline
#if defined(__cplusplus)
#define hps_inline inline
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#define hps_inline inline
#elif defined(_MSC_VER)
#define hps_inline __inline
#elif defined(__GNUC__)
#define hps_inline __inline__
#else
#define hps_inline
#endif
#endif



#define hps_static_inline static hps_inline

#endif //OPEN5GS_HPS_INLINE_H


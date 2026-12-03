#ifndef HPS_BASE_HPS_VERSION_H
#define HPS_BASE_HPS_VERSION_H

/**
 * @file base/hps_version.h
 * @brief HPS common-header API version constants and comparison.
 */

/* Placeholder inherited from source headers: review package version
 * before release. This is NOT the Open5GS product version. */
#define HPS_VERSION_MAJOR 0
#define HPS_VERSION_MINOR 1
#define HPS_VERSION_PATCH 0
#define HPS_VERSION_STRING "0.1.0"
#define HPS_VERSION_AT_LEAST(major, minor, patch) \
    ((HPS_VERSION_MAJOR > (major)) || \
     (HPS_VERSION_MAJOR == (major) && HPS_VERSION_MINOR > (minor)) || \
     (HPS_VERSION_MAJOR == (major) && HPS_VERSION_MINOR == (minor) && \
      HPS_VERSION_PATCH >= (patch)))

#endif /* HPS_BASE_HPS_VERSION_H */

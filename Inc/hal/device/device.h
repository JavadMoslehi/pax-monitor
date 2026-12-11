#ifndef HAL_DEVICE_DEVICE_H
#define HAL_DEVICE_DEVICE_H

typedef struct {
    unsigned char model;
    unsigned char has_contactless_reader;
    unsigned char has_contact_reader;
} device;

#endif /* HAL_DEVICE_DEVICE_H */

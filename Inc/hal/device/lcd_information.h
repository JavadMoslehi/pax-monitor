#ifndef HAL_DEVICE_LCD_INFORMATION_H
#define HAL_DEVICE_LCD_INFORMATION_H

#include "hps/base/hps_common.h"
#include "hps/base/hps_expression.h"


typedef struct {
    unsigned int width;
    unsigned int height;
} lcd_information;

#ifdef __cplusplus
extern "C" {
#endif

#define LCD_INFORMATION_INIT(width_, height_) \
    { (width_), (height_) }

/* Initialize caller storage and return self, or NULL for a null destination. */
lcd_information *lcd_information_init(
    lcd_information *self, unsigned int width, unsigned int height);

/* Caller-owned storage. Copy/move reject NULL without changing either object.
 * Move resets a distinct source. Text capacity includes the trailing NUL. */
lcd_information *(lcd_information_default)(lcd_information *self);
lcd_information *(lcd_information_copy)(lcd_information *self, const lcd_information *other);
lcd_information *(lcd_information_move)(lcd_information *self, lcd_information *other);
void (lcd_information_clear)(lcd_information *self);
void (lcd_information_swap)(lcd_information *a, lcd_information *b);
bool (lcd_information_is_valid)(const lcd_information *self);
bool (lcd_information_equals)(const lcd_information *a, const lcd_information *b);
bool (lcd_information_is_default)(const lcd_information *self);
uint8_t *(lcd_information_to_string)(const lcd_information *self, uint8_t *buffer, size_t capacity);

lcd_information (lcd_information_value)(unsigned int width_, unsigned int height_);
lcd_information (lcd_information_make)(unsigned int width_, unsigned int height_);

#if HPS_C_IS_C99
#define lcd_information_make(width_, height_) \
    HPS_LVALUE(lcd_information, \
    .width = (width_), .height = (height_))
#else
#define lcd_information_make lcd_information_value
#endif

/* NULL setters do nothing. NULL getters return the zero value. */
void lcd_information_set_width(lcd_information *const self, unsigned int value);
unsigned int lcd_information_get_width(const lcd_information *const self);
void lcd_information_set_height(lcd_information *const self, unsigned int value);
unsigned int lcd_information_get_height(const lcd_information *const self);

#ifdef __cplusplus
}
#endif

#endif /* HAL_DEVICE_LCD_INFORMATION_H */

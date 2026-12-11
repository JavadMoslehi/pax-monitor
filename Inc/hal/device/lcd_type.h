#ifndef HAL_DEVICE_LCD_TYPE_H
#define HAL_DEVICE_LCD_TYPE_H

typedef union {
	unsigned char mono;
	unsigned char color;
	unsigned char touch;
} lcd_type;

#endif /* HAL_DEVICE_LCD_TYPE_H */

#include "hps/ui/hps_rgb_color.h"
/* ================================================================================================================================= */
unsigned int rgb_color_get_rgb(unsigned char red_value, unsigned char green_value, unsigned char blue_value) {
	unsigned int rgb = 0x00000000;

	rgb = (((((red_value << 0) << 8) | green_value) << 8) | blue_value);
	return rgb;
}
unsigned int rgb_color_get_orgb(unsigned char opacity_value, unsigned char red_value, unsigned char green_value, unsigned char blue_value) {
	unsigned int orgb = 0x00000000;
	orgb = ((((((opacity_value << 0) << 8) | red_value) << 8) | green_value) << 8 | blue_value);
	return orgb;
}
/* ================================================================================================================================= */
unsigned int rgb_color_get_color(unsigned char opacity_value, unsigned int input_rgb_color) {
	unsigned int rgbColor = input_rgb_color;
	rgb_color_set_opacity(&rgbColor, opacity_value);
	return rgbColor;
}
/* ================================================================================================================================= */

int rgb_color_set_opacity(unsigned int* thisRgbColor, unsigned char opacity_value) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((opacity_value << 0) << 24);
	return 0;
}
int rgb_color_set_red(unsigned int* thisRgbColor, unsigned char red_value) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((red_value << 0) << 16);
	return 0;
}
int rgb_color_set_green(unsigned int* thisRgbColor, unsigned char green_value) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((green_value << 0) << 8);
	return 0;
}
int rgb_color_set_blue(unsigned int* thisRgbColor, unsigned char blue_value) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((blue_value << 0) << 0);
	return 0;
}
/* ================================================================================================================================= */
int rgb_color_get_opacity(unsigned int* thisRgbColor, unsigned char* outputOpacity) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputOpacity == NULL) {
		return -2;
	}
	*outputOpacity = (unsigned char)(((*thisRgbColor) >> 0) >> 24);
	return 0;
}
int rgb_color_get_red(unsigned int* thisRgbColor, unsigned char* outputRed) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputRed == NULL) {
		return -2;
	}
	*outputRed = (unsigned char)(((*thisRgbColor) >> 0) >> 16);
	return 0;
}
int rgb_color_get_green(unsigned int* thisRgbColor, unsigned char* outputGreen) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputGreen == NULL) {
		return -2;
	}
	*outputGreen = (unsigned char)(((*thisRgbColor) >> 0) >> 8);
	return 0;
}
int rgb_color_get_blue(unsigned int* thisRgbColor, unsigned char* outputBlue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputBlue == NULL) {
		return -2;
	}
	*outputBlue = (unsigned char)(((*thisRgbColor) >> 0) >> 0);
	return 0;
}
/* ================================================================================================================================= */



/* ================================================================================================================================= */




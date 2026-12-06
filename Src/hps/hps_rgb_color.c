#include "hps/hps_rgb_color.h"
//=================================================================================================================================
unsigned int rgbColor_getRGB(unsigned char redValue, unsigned char greenValue, unsigned char blueValue) {
	unsigned int rgb = 0x00000000;
	//printf("rgb: %X\n", redValue << 0);
	//printf("rgb: %X\n", ((redValue << 0) << 8));
	//printf("rgb: %X\n", ((redValue << 0) << 8) | greenValue);
	//printf("rgb: %X\n", (((redValue << 0) << 8) | greenValue) << 8);
	//printf("rgb: %X\n", ((((redValue << 0) << 8) | greenValue) << 8) | blueValue);

	rgb = (((((redValue << 0) << 8) | greenValue) << 8) | blueValue);
	return rgb;
}
unsigned int rgbColor_getORGB(unsigned char opacityValue, unsigned char redValue, unsigned char greenValue, unsigned char blueValue) {
	unsigned int orgb = 0x00000000;
	orgb = ((((((opacityValue << 0) << 8) | redValue) << 8) | greenValue) << 8 | blueValue);
	return orgb;
}
//=================================================================================================================================
unsigned int rgbColor_getColor(unsigned char opacityValue, unsigned int inputRgbColor) {
	unsigned int rgbColor = inputRgbColor;
	rgbColor_setOpacity(&rgbColor, opacityValue);
	return rgbColor;
}
//=================================================================================================================================

int rgbColor_setOpacity(unsigned int* thisRgbColor, unsigned char opacityValue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((opacityValue << 0) << 24);
	return 0;
}
int rgbColor_setRed(unsigned int* thisRgbColor, unsigned char redValue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((redValue << 0) << 16);
	return 0;
}
int rgbColor_setGreen(unsigned int* thisRgbColor, unsigned char greenValue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((greenValue << 0) << 8);
	return 0;
}
int rgbColor_setBlue(unsigned int* thisRgbColor, unsigned char blueValue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((blueValue << 0) << 0);
	return 0;
}
//=================================================================================================================================
int rgbColor_getOpacity(unsigned int* thisRgbColor, unsigned char* outputOpacity) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputOpacity == NULL) {
		return -2;
	}
	*outputOpacity = (unsigned char)(((*thisRgbColor) >> 0) >> 24);
	return 0;
}
int rgbColor_getRed(unsigned int* thisRgbColor, unsigned char* outputRed) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputRed == NULL) {
		return -2;
	}
	*outputRed = (unsigned char)(((*thisRgbColor) >> 0) >> 16);
	return 0;
}
int rgbColor_getGreen(unsigned int* thisRgbColor, unsigned char* outputGreen) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputGreen == NULL) {
		return -2;
	}
	*outputGreen = (unsigned char)(((*thisRgbColor) >> 0) >> 8);
	return 0;
}
int rgbColor_getBlue(unsigned int* thisRgbColor, unsigned char* outputBlue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputBlue == NULL) {
		return -2;
	}
	*outputBlue = (unsigned char)(((*thisRgbColor) >> 0) >> 0);
	return 0;
}
//=================================================================================================================================



//=================================================================================================================================




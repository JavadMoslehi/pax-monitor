#ifndef APP_CONFIG_HDLC_H
#define APP_CONFIG_HDLC_H


typedef struct { 
	char telephone_number1[16 + 1];
	char telephone_number2[16 + 1];
	unsigned char nii[5];
	unsigned char tone_status;
	unsigned char baudrate;
	char reserved[27];
} Hdlc;

#endif /* APP_CONFIG_HDLC_H */

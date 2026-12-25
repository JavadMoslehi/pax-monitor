#ifndef BUILD_VENON_CONFIG_H
#define BUILD_VENON_CONFIG_H

/* TP50 R84503 marks 100111 as a test code. Define the approved six-digit
 * string here for a production deployment, then clean and rebuild. */
/* Example syntax only: #define VENON_APPROVED_INQUIRY_CODE "NNNNNN" */
#ifdef VENON_APPROVED_INQUIRY_CODE
#define VENON_INQUIRY_CODE VENON_APPROVED_INQUIRY_CODE
#else
#define VENON_INQUIRY_CODE "100111"
#endif
#endif

#ifndef MONITOR_ISO8583_LENGTHS_H
#define MONITOR_ISO8583_LENGTHS_H

/* PAX Monitor profile lengths. Suffixes distinguish wire bytes, decimal
 * digits and text characters. LEGACY_LENGTH entries preserve profile values
 * whose unit depends on the legacy field handler. */
#define MONITOR_ISO8583_TPDU_BYTES                            5
#define MONITOR_ISO8583_MTI_BCD_BYTES                         2
#define MONITOR_ISO8583_PRIMARY_BITMAP_BYTES                  8
#define MONITOR_ISO8583_PAN_MAX_DIGITS                        19
#define MONITOR_ISO8583_PROCESSING_CODE_BCD_BYTES             3
#define MONITOR_ISO8583_AMOUNT_DIGITS                         12
#define MONITOR_ISO8583_STAN_BCD_BYTES                        3
#define MONITOR_ISO8583_DATETIME_DIGITS                       14
#define MONITOR_ISO8583_EXPIRY_DATE_DIGITS                    4
#define MONITOR_ISO8583_ENTRY_MODE_BYTES                      2
#define MONITOR_ISO8583_NII_LEGACY_LENGTH                     4
#define MONITOR_ISO8583_TRACK2_MAX_CHARS                      37
#define MONITOR_ISO8583_RRN_CHARS                             12
#define MONITOR_ISO8583_AUTHORIZATION_ID_CHARS                6
#define MONITOR_ISO8583_RESPONSE_CODE_CHARS                   2
#define MONITOR_ISO8583_TERMINAL_ID_CHARS                     8
#define MONITOR_ISO8583_MERCHANT_ID_CHARS                     15
#define MONITOR_ISO8583_PIN_BLOCK_BYTES                       8
#define MONITOR_ISO8583_LLLVAR_LENGTH_DIGITS                  3
#define MONITOR_ISO8583_INVOICE_NUMBER_CHARS                  6
#define MONITOR_ISO8583_CHARGE_LEGACY_LENGTH                  18
#define MONITOR_ISO8583_SALE_ID_MAX_CHARS                     30
#define MONITOR_ISO8583_BILL_ID_MAX_CHARS                     20
#define MONITOR_ISO8583_PAYMENT_ID_MAX_CHARS                  20
#define MONITOR_ISO8583_LLVAR_LENGTH_DIGITS                   2
#define MONITOR_ISO8583_TRANSACTION_NAME_MAX_CHARS            11
#define MONITOR_ISO8583_LEGACY_KEY_BYTES                      8
#define MONITOR_ISO8583_MAC_BYTES                             8
#define MONITOR_ISO8583_LEGACY_MAC_BLOCK_LENGTH               16
#define MONITOR_ISO8583_FIELD_7_DIGITS                        10
#define MONITOR_ISO8583_FIELD_56_BYTES                        29
#define MONITOR_ISO8583_FIELD_44_LEGACY_LENGTH                2

#endif /* MONITOR_ISO8583_LENGTHS_H */

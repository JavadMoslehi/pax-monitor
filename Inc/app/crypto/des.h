#ifndef __DES_H__
#define __DES_H__

#include "app/base/primitive_types.h"
#include "app/base/primitive_types.h"
#include "hps/string/cstr.h"
#include "app/time/date_time.h"
#include "hal/device/hal_timer.h"
#include "hal/device/hal_battery.h"
#include "hps/ui/hps_rgb_color.h"
#include "app/merchant/business_id.h"
#include "app/tx/transaction_types.h"
#include "app/menu/menu_types.h"
#include "hal/device/hal_keyboard.h"
#include "hal/ui/hal_display.h"
#include "hal/card/hal_magcard_reader.h"
#include "app/receipt/printer.h"
#include "hal/card/hal_smart.h"
#include "hal/card/hal_picc_reader.h"
#include "app/config/shift.h"
#include "hal/storage/hal_storage.h"
#include "pal/ui/pal_bitmap.h"
#include "app/menu/menu.h"
#include "app/customer/customer.h"
#include "app/ui/app_ui.h"
#include "app/protocol/messaging.h"
#include "app/tx/transaction.h"
#include "app/receipt/receipt.h"
#include "app/terminal/terminal.h"
#include "hal/net/hal_net.h"
#include "app/crypto/des.h"
#include "app/protocol/iso8583_message.h"
#include "app/config/terminal_config.h"
#include "pal/monitor/pal_serial.h"
#include "pal/ui/pal_font.h"
#include "app/i18n/language.h"
#include "hal/device/hal_hw_spec.h"
#include "app/base/version.h"

void pv_x_or(unsigned char* entre1,unsigned char* entre2,unsigned char* sortie);
void pv_compress(unsigned char* target,unsigned char* source);
int pv_odd(int x);
int pv_byte_bin(unsigned char c,unsigned char s[9]);
unsigned char pv_bin_byte(unsigned char s[9]);
unsigned char pv_pos(unsigned char s[],unsigned char c);
unsigned char pv_hexa_byte(unsigned char s[3]);
int pv_transpose(unsigned char Data[64+1], unsigned char T[64+1],int n);
int pv_rotate(unsigned char Key[64+1]);
int pv_calcul_i_key(unsigned char x_key[64+1]);
int pv_split(unsigned char rn[32+1], unsigned char Ln[32+1], unsigned char A[64+1]);
int pv_expand(unsigned char A[64+1],unsigned char rn[32+1],unsigned char Ln[32+1]);
int pv_f(int i, unsigned char rn_ln[32+1], unsigned char X[64+1]);
int pv_binary(unsigned char var_dec_r[8+1],unsigned char array_bin_r[64+1]);
int pv_binary_1(unsigned char array_bin_r[64+1] ,unsigned char var_dec_r[8+1]);
int pv_hexa_decimal(unsigned char var_dec_r[8+1] , unsigned char var_hex_r[16+1]);
int pv_hexa_decimal_1(unsigned char var_hex_r[16+1]  , unsigned char var_dec_r[8+1]);
int pv_des_bin(int funct , unsigned char plain_text[64+1] , unsigned char Key[64+1] , unsigned char cipher_text[64+1]);
int pv_des_chr(int funct , unsigned char plain_text[8+1] , unsigned char Key[8+1] , unsigned char cipher_text[8+1]);
int pv_des_hex(int funct,unsigned char plain_text[16+1],unsigned char Key[16+1],unsigned char cipher_text[16+1]);
int pv_des(int funct,unsigned char Format,unsigned char plain_text[64+1],unsigned char Key[64+1],unsigned char cipher_text[64+1]);
/* ^ B = Binary      */
/*   H = Hexadecimal */
/*   C = Character   */
int des_encrypte(unsigned char Source[] ,unsigned char Key[]);
int pv_decrypt_hex(unsigned char Source[] , unsigned char Key[]);
int pv_encrypte_hex(unsigned char Source[] , unsigned char Key[]);
int des_decrypte(unsigned char Source[] , unsigned char Key[]);
int pv_kcv_hex(unsigned char Source[]);
int pv_kcv(unsigned char Source[]);
int pv_kcv_1(unsigned char *Source);
char pv_decomp_f(char w);
void pv_decomp(char x,char *r);
void pv_decomp_all(char A[8],char B[16]);
void pv_decimalisation(char table_decimalisation[17],char cle[17]);
unsigned char pv_comp_g(unsigned char w);
void pv_comp(unsigned char *x,unsigned char *r);
void pv_comp_all(unsigned char A[16],unsigned char B[8]);
void pv_x_or(unsigned char* entre1,unsigned char* entre2,unsigned char* sortie);
void pv_numeric_extract(char *entree,char *sortie);			 
bool pv_calculate_mac(unsigned char* tak_lmk,int data_len,unsigned char* data,unsigned char* error_code,unsigned char* mac);

void des_encrypt_pf(unsigned char* plainText, unsigned char* key, unsigned char* cipherText_Hex, bool PAD);
void des_decrypt_pf(unsigned char* cipherText_Hex, unsigned char* key, unsigned char* plainText, bool PAD);
void des_decrypt_pf_full(char* _cipher ,char* _key ,char* _fulltext , bool PAD);
void des_encrypt_pf_full(char* _fulltext ,char* _key, char* _cipher , bool PAD);


/* PIN block encryption & hex conversion helpers */
void common_encrypt_pin(transaction_t* pTranInfo);
char common_int_to_hex(int num);
int common_hex_to_int(char c);
void common_hex_string_to_binary(char* input, char* output, int inputlength);
void hexstring_to_hex(char* hex_string, char* hex);

#endif


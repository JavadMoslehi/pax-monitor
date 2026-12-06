#ifndef __DES_H__
#define __DES_H__

#include "PrimitiveTypes.h"
#include "PrimitiveTypes.h"
#include "hps/string/cstr.h"
#include "DateTime.h"
#include "Timer.h"
#include "Battery.h"
#include "RgbColor.h"
#include "merchant/business_id.h"
#include "TransactionTypes.h"
#include "MenuTypes.h"
#include "Keyboard.h"
#include "Display.h"
#include "MagneticCardReader.h"
#include "Printer.h"
#include "Smart.h"
#include "PiccReader.h"
#include "Shift.h"
#include "FileManagement.h"
#include "Bitmap.h"
#include "Menu.h"
#include "Customer.h"
#include "UI.h"
#include "Messaging.h"
#include "Transaction.h"
#include "Reciept.h"
#include "Terminal.h"
#include "hal/hal_net.h"
#include "DES.h"
#include "Iso8583Message.h"
#include "TerminalConfig.h"
#include "BarcodePrint.h"
#include "pal/pal_serial.h"
#include "pal/pax/pal_pax_font.h"
#include "Language.h"
#include "HardwareSpecification.h"
#include "Version.h"

void pv_x_or(unsigned char* entre1,unsigned char* entre2,unsigned char* sortie);
void pv_compress(unsigned char* target,unsigned char* source);
int pv_odd(int x);
int pv_ByteBin(unsigned char c,unsigned char s[9]);
unsigned char pv_BinByte(unsigned char s[9]);
unsigned char pv_pos(unsigned char s[],unsigned char c);
unsigned char pv_HexaByte(unsigned char s[3]);
int pv_Transpose(unsigned char Data[64+1], unsigned char T[64+1],int n);
int pv_Rotate(unsigned char Key[64+1]);
int pv_Calcul_I_Key(unsigned char xKey[64+1]);
int pv_Split(unsigned char Rn[32+1], unsigned char Ln[32+1], unsigned char A[64+1]);
int pv_Expand(unsigned char A[64+1],unsigned char Rn[32+1],unsigned char Ln[32+1]);
int pv_F(int i, unsigned char RnLn[32+1], unsigned char X[64+1]);
int pv_Binary(unsigned char VarDecR[8+1],unsigned char ArrayBinR[64+1]);
int pv_Binary_1(unsigned char ArrayBinR[64+1] ,unsigned char VarDecR[8+1]);
int pv_HexaDecimal(unsigned char VarDecR[8+1] , unsigned char VarHexR[16+1]);
int pv_HexaDecimal_1(unsigned char VarHexR[16+1]  , unsigned char VarDecR[8+1]);
int pv_DES_Bin(int Funct , unsigned char PlainText[64+1] , unsigned char Key[64+1] , unsigned char CipherText[64+1]);
int pv_DES_Chr(int Funct , unsigned char PlainText[8+1] , unsigned char Key[8+1] , unsigned char CipherText[8+1]);
int pv_DES_Hex(int Funct,unsigned char PlainText[16+1],unsigned char Key[16+1],unsigned char CipherText[16+1]);
int pv_DES(int Funct,unsigned char Format,unsigned char PlainText[64+1],unsigned char Key[64+1],unsigned char CipherText[64+1]);
/* ^ B = Binary      */
/*   H = Hexadecimal */
/*   C = Character   */
int des_Encrypte(unsigned char Source[] ,unsigned char Key[]);
int pv_Decrypt_hex(unsigned char Source[] , unsigned char Key[]);
int pv_Encrypte_hex(unsigned char Source[] , unsigned char Key[]);
int des_Decrypte(unsigned char Source[] , unsigned char Key[]);
int pv_KCV_hex(unsigned char Source[]);
int pv_KCV(unsigned char Source[]);
int pv_KCV_1(unsigned char *Source);
char pv_decomp_f(char w);
void pv_decomp(char x,char *r);
void pv_decomp_all(char A[8],char B[16]);
void pv_decimalisation(char table_decimalisation[17],char cle[17]);
unsigned char pv_comp_g(unsigned char w);
void pv_comp(unsigned char *x,unsigned char *r);
void pv_comp_all(unsigned char A[16],unsigned char B[8]);
void pv_x_or(unsigned char* entre1,unsigned char* entre2,unsigned char* sortie);
void pv_numeric_extract(char *entree,char *sortie);			 
bool pv_CalculateMac(unsigned char* tak_lmk,int data_len,unsigned char* data,unsigned char* error_code,unsigned char* mac);

void des_encrypt_pf(unsigned char* plainText, unsigned char* key, unsigned char* cipherText_Hex, bool PAD);
void des_decrypt_pf(unsigned char* cipherText_Hex, unsigned char* key, unsigned char* plainText, bool PAD);
void des_decrypt_pf_full(char* _cipher ,char* _key ,char* _fulltext , bool PAD);
void des_encrypt_pf_full(char* _fulltext ,char* _key, char* _cipher , bool PAD);


/* PIN block encryption & hex conversion helpers */
void common_EncryptPin(Transaction* pTranInfo);
char common_IntToHex(int num);
int common_HexToInt(char c);
void common_HexStringToBinary(char* input, char* output, int inputlength);
void Hexstring_to_Hex(char* hexString, char* hex);

#endif


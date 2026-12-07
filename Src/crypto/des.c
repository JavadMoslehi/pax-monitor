
#include "crypto/des.h"
#include "hps/memory/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(des_expand_pool, 2048u, 2u)
HPS_BUFFER_POOL_DEFINE(des_block_pool, 16u, 16u)

unsigned char tab_initial_tr[64] = {
   58 , 50 , 42 , 34 , 26 , 18 , 10 ,  2,
   60 , 52 , 44 , 36 , 28 , 20 , 12 ,  4,
   62 , 54 , 46 , 38 , 30 , 22 , 14 ,  6,
   64 , 56 , 48 , 40 , 32 , 24 , 16 ,  8,
   57 , 49 , 41 , 33 , 25 , 17 ,  9 ,  1,
   59 , 51 , 43 , 35 , 27,  19 , 11 ,  3,
   61 , 53 , 45 , 37 , 29 , 21 , 13 ,  5,
   63 , 55 , 47 , 39 , 31 , 23 , 15 ,  7
};

unsigned char tab_final_tr[64]   =  {
   40 ,  8 , 48 , 16 , 56 , 24 , 64 , 32 ,
   39 ,  7 , 47 , 15 , 55 , 23 , 63 , 31 ,
   38 ,  6 , 46 , 14 , 54 , 22 , 62 , 30 ,
   37 ,  5 , 45 , 13 , 53 , 21 , 61 , 29 ,
   36 ,  4 , 44 , 12 , 52 , 20 , 60 , 28 ,
   35 ,  3 , 43 , 11 , 51 , 19 , 59 , 27 ,
   34 ,  2 , 42 , 10 , 50 , 18 , 58 , 26 ,
   33 ,  1 , 41 ,  9 , 49 , 17 , 57 , 25
};

unsigned char tab_swap[64]      = {
   33 , 34 , 35 , 36 , 37 , 38 , 39 , 40 ,
   41 , 42 , 43 , 44 , 45 , 46 , 47 , 48 ,
   49 , 50 , 51 , 52 , 53 , 54 , 55 , 56 ,
   57 , 58 , 59 , 60 , 61 , 62 , 63 , 64 ,
   1 ,  2 ,  3 ,  4 ,  5 ,  6 ,  7 ,  8 ,
   9 , 10 , 11 , 12 , 13 , 14 , 15 , 16 ,
   17 , 18 , 19 , 20 , 21 , 22 , 23 , 24 ,
   25 , 26 , 27 , 28 , 29 , 30 , 31 , 32    };

unsigned char tab_key_tr1[64]    = {
   57 , 49 , 41 , 33 , 25 , 17 ,  9 ,  1 ,
   58 , 50 , 42 , 34 , 26 , 18 , 10 ,  2 ,
   59 , 51 , 43 , 35 , 27 , 19 , 11 ,  3 ,
   60 , 52 , 44 , 36 , 63 , 55 , 47 , 39 ,
   31 , 23 , 15 ,  7 , 62 , 54 , 46 , 38 ,
   30 , 22 , 14 ,  6 , 61 , 53 , 45 , 37 ,
   29 , 21 , 13 ,  5 , 28 , 20 , 12 ,  4 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0    
};

unsigned char tab_key_tr2[64]    = {
   14 , 17 , 11 , 24 ,  1 ,  5 ,  3 , 28 ,
   15 ,  6 , 21 , 10 , 23 , 19 , 12 ,  4 ,
   26 ,  8 , 16 ,  7 , 27 , 20 , 13 ,  2 ,
   41 , 52 , 31 , 37 , 47 , 55 , 30 , 40 ,
   51 , 45 , 33 , 48 , 44 , 49 , 39 , 56 ,
   34 , 53 , 46 , 42 , 50 , 36 , 29 , 32 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0    };

unsigned char tab_etr[64]       = {
   32 ,  1 ,  2 ,  3 ,  4 ,  5 ,  4 ,  5 ,
   6 ,  7 ,  8 ,  9 ,  8 ,  9 , 10 , 11 ,
   12 , 13 , 12 , 13 , 14 , 15 , 16 , 17 ,
   16 , 17 , 18 , 19 , 20 , 21 , 20 , 21 ,
   22 , 23 , 24 , 25 , 24 , 25 , 26 , 27 ,
   28 , 29 , 28 , 29 , 30 , 31 , 32 ,  1 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0    };

unsigned char tab_ptr[64]       = {
   16 ,  7 , 20 , 21 , 29 , 12 , 28 , 17 ,
   1 , 15 , 23 , 26 ,  5 , 18 , 31 , 10 ,
   2 ,  8 , 24 , 14 , 32 , 27 ,  3 ,  9 ,
   19 , 13 , 30 ,  6 , 22 , 11 ,  4 , 25 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0    };

unsigned char tab_s[512]        = {
   14 ,  4 , 13 ,  1 ,  2 , 15 , 11 ,  8 ,  3 , 10 ,
   6 , 12 ,  5 ,  9 ,  0 ,  7 ,  0 , 15 ,  7 ,  4 ,
   14 ,  2 , 13 ,  1 , 10 ,  6 , 12 , 11 ,  9 ,  5 ,
   3 ,  8 ,  4 ,  1 , 14 ,  8 , 13 ,  6 ,  2 , 11 ,
   15 , 12 ,  9 ,  7 ,  3 , 10 ,  5 ,  0 , 15 , 12 ,
   8 ,  2 ,  4 ,  9 ,  1 ,  7 ,  5 , 11 ,  3 , 14 ,
   10 ,  0 ,  6 , 13 , 15 ,  1 ,  8 , 14 ,  6 , 11 ,
   3 ,  4 ,  9 ,  7 ,  2 , 13 , 12 ,  0 ,  5 , 10 ,
   3 , 13 ,  4 ,  7 , 15 ,  2 ,  8 , 14 , 12 ,  0 ,
   1 , 10 ,  6 ,  9 , 11 ,  5 ,  0 , 14 ,  7 , 11 ,
   10 ,  4 , 13 ,  1 ,  5 ,  8 , 12 ,  6 ,  9 ,  3 ,
   2 , 15 , 13 ,  8 , 10 ,  1 ,  3 , 15 ,  4 ,  2 ,
   11 ,  6 ,  7 , 12 ,  0 ,  5 , 14 ,  9 , 10 ,  0 ,
   9 , 14 ,  6 ,  3 , 15 ,  5 ,  1 , 13 , 12 ,  7 ,
   11 ,  4 ,  2 ,  8 , 13 ,  7 ,  0 ,  9 ,  3 ,  4 ,
   6 , 10 ,  2 ,  8 ,  5 , 14 , 12 , 11 , 15 ,  1 ,
   13 ,  6 ,  4 ,  9 ,  8 , 15 ,  3 ,  0 , 11 ,  1 ,
   2 , 12 ,  5 , 10 , 14 ,  7 ,  1 , 10 , 13 ,  0 ,
   6 ,  9 ,  8 ,  7 ,  4 , 15 , 14 ,  3 , 11 ,  5 ,
   2 , 12 ,  7 , 13 , 14 ,  3 ,  0 ,  6 ,  9 , 10 ,
   1 ,  2 ,  8 ,  5 , 11 , 12 ,  4 , 15 , 13 ,  8 ,
   11 ,  5 ,  6 , 15 ,  0 ,  3 ,  4 ,  7 ,  2 , 12 ,
   1 , 10 , 14 ,  9 , 10 ,  6 ,  9 ,  0 , 12 , 11 ,
   7 , 13 , 15 ,  1 ,  3 , 14 ,  5 ,  2 ,  8 ,  4 ,
   3 , 15 ,  0 ,  6 , 10 ,  1 , 13 ,  8 ,  9 ,  4 ,
   5 , 11 , 12 ,  7 ,  2 , 14 ,  2 , 12 ,  4 ,  1 ,
   7 , 10 , 11 ,  6 ,  8 ,  5 ,  3 , 15 , 13 ,  0 ,
   14 ,  9 , 14 , 11 ,  2 , 12 ,  4 ,  7 , 13 ,  1 ,
   5 ,  0 , 15 , 10 ,  3 ,  9 ,  8 ,  6 ,  4 ,  2 ,
   1 , 11 , 10 , 13 ,  7 ,  8 , 15 ,  9 , 12 ,  5 ,
   6 ,  3 ,  0 , 14 , 11 ,  8 , 12 ,  7 ,  1 , 14 ,
   2 , 13 ,  6 , 15 ,  0 ,  9 , 10 ,  4 ,  5 ,  3 ,
   12 ,  1 , 10 , 15 ,  9 ,  2 ,  6 ,  8 ,  0 , 13 ,
   3 ,  4 , 14 ,  7 ,  5 , 11 , 10 , 15 ,  4 ,  2 ,
   7 , 12 ,  9 ,  5 ,  6 ,  1 , 13 , 14 ,  0 , 11 ,
   3 ,  8 ,  9 , 14 , 15 ,  5 ,  2 ,  8 , 12 ,  3 ,
   7 ,  0 ,  4 , 10 ,  1 , 13 , 11 ,  6 ,  4 ,  3 ,
   2 , 12 ,  9 ,  5 , 15 , 10 , 11 , 14 ,  1 ,  7 ,
   6 ,  0 ,  8 , 13 ,  4 , 11 ,  2 , 14 , 15 ,  0 ,
   8 , 13 ,  3 , 12 ,  9 ,  7 ,  5 , 10 ,  6 ,  1 ,
   13 ,  0 , 11 ,  7 ,  4 ,  9 ,  1 , 10 , 14 ,  3 ,
   5 , 12 ,  2 , 15 ,  8 ,  6 ,  1 ,  4 , 11 , 13 ,
   12 ,  3 ,  7 , 14 , 10 , 15 ,  6 ,  8 ,  0 ,  5 ,
   9 ,  2 ,  6 , 11 , 13 ,  8 ,  1 ,  4 , 10 ,  7 ,
   9 ,  5 ,  0 , 15 , 14 ,  2 ,  3 , 12 , 13 ,  2 ,
   8 ,  4 ,  6 , 15 , 11 ,  1 , 10 ,  9 ,  3 , 14 ,
   5 ,  0 , 12 ,  7 ,  1 , 15 , 13 ,  8 , 10 ,  3 ,
   7 ,  4 , 12 ,  5 ,  6 , 11 ,  0 , 14 ,  9 ,  2 ,
   7 , 11 ,  4 ,  1 ,  9 , 12 , 14 ,  2 ,  0 ,  6 ,
   10 , 13 , 15 ,  3 ,  5 ,  8 ,  2 ,  1 , 14 ,  7 ,
   4 , 10 ,  8 , 13 , 15 , 12 ,  9 ,  0 ,  3 ,  5 ,
   6 , 11                                            };

unsigned char tab_rots[16] = {
   1 ,  1 ,  2 ,  2 ,  2 ,  2 ,  2 ,  2 ,
   1 ,  2 ,  2 ,  2 ,  2 ,  2 ,  2 ,  1
};


unsigned char S[8][64];

unsigned char rots[16+1];

unsigned char i_key[16][64];

unsigned char rn[32 + 1];
unsigned char Ln[32 + 1];

void pv_compress(unsigned char *target, unsigned char * source) {
	int i;
	unsigned char   a;
	unsigned char   b;
	unsigned char   c;
	
	for (i = 0; i < 8; i++) {
		a = *(source + 2 * i);
		b = *(source + 2 * i + 1);
		c = 0x00;
		if (a == 0x41) a = 0x0A;
		else
			if (a == 0x42) a = 0x0B;
			else
				if (a == 0x43) a = 0x0C;
				else
					if (a == 0x44) a = 0x0D;
					else
						if (a == 0x45) a = 0x0E;
						else
							if (a == 0x46) a = 0x0F;
		
		if (b == 0x41) b = 0x0A;
		else
			if (b == 0x42) b = 0x0B;
			else
				if (b == 0x43) b = 0x0C;
				else
					if (b == 0x44) b = 0x0D;
					else
						if (b == 0x45) b = 0x0E;
						else
							if (b == 0x46) b = 0x0F;
		
		c = (unsigned char) ((a << 4) & 0xF0) | (b & 0x0F);
		
		*(target +  i)  = c;
   }
   return;
}


/**********************************************************************/
/*       odd(x) donne 1 si son argument est impair et 0 sinon         */
/**********************************************************************/
int pv_odd(int x) {
   return(x & 1);
}


/**********************************************************************/
/*       ByteBin(c,s) remplit le deuxieme argument qui est une chaine */
/*       par la representation binaire du premier argument            */
/**********************************************************************/
int pv_byte_bin(unsigned char c, unsigned char s[9]) {
	unsigned char i;
	s[8] = 0;
	for (i = 0; i < 8; ++i) {
		s[7 - i] = (c & 1) + 48;
		c = (c >> 1);
	}
	return(0);
}

/**********************************************************************/
/*       BinByte(s) convertit en decimal la chaine de caracteres s    */
/*                  representant un nombre binaire                    */
/**********************************************************************/

unsigned char pv_bin_byte(unsigned char s[9]) {
	unsigned char i, r = 0;

	for (i = 0; i < 8; ++i)
	{
		r = 2 * r + (s[i] - 48);
	}
	return(r);
}

/**********************************************************************/
/*       pos(s,c) donne la premiere occurence du caractere c          */
/*                dans la chaine de caracteres s                      */
/**********************************************************************/
unsigned char pv_pos(unsigned char s[], unsigned char c) {
	unsigned char i;
	i = 0;
	while ((s[i] != c) && (s[i] != '\0') && (i < 255)) {
		i++;
	}
	return(i);
}

/**********************************************************************/
/*       HexaByte(s) convertit en decimal la chaine de caracteres s   */
/*                  representant un nombre hexadecimal                */
/**********************************************************************/
unsigned char pv_hexa_byte(unsigned char s[3]) {
	unsigned char hexa[17];

	strcpy((char *)hexa, "0123456789ABCDEF");
	return((unsigned char)16 * (pv_pos(hexa, s[0])) + (pv_pos(hexa, s[1])));
}

/**********************************************************************/

int pv_transpose(unsigned char Data[64 + 1], unsigned char T[64 + 1], int n) {
	unsigned char X[64 + 1];
	int i;
	memcpy(X, Data, 64);
	for (i = 0; i < n; ++i) Data[i] = X[T[i] - 1];
	return(0);
}

/**********************************************************************/

int pv_rotate(unsigned char Key[64 + 1]) {
	unsigned char i, x;
	x = Key[0];
	for (i = 0; i < 55; i++) Key[i] = Key[i + 1];
	Key[55] = Key[27];
	Key[27] = x;
	return(0);
}

/**********************************************************************/

int pv_calcul_i_key(unsigned char x_key[64 + 1]) {
	unsigned char Key[64 + 1];
	unsigned char i, j;

	memcpy(Key, x_key, 64);
	for (i = 0; i <= 15; ++i) {
		for (j = 1; j <= rots[i]; ++j)
			pv_rotate(Key);
		memcpy(i_key[i], Key, 64);
		pv_transpose(i_key[i], tab_key_tr2, 48);
	}
	return(0);
}

/**********************************************************************/

int pv_split(unsigned char rn[32 + 1], unsigned char Ln[32 + 1], unsigned char A[64 + 1]) {
	unsigned char i;

	for (i = 0; i < 32; ++i)   Ln[i] = A[i];
	for (i = 32; i < 64; ++i)  rn[i - 32] = A[i];
	return(0);
}

/**********************************************************************/

int pv_expand(unsigned char A[64 + 1], unsigned char rn[32 + 1], unsigned char Ln[32 + 1]) {
	unsigned char i;

	for (i = 0; i < 32; ++i)   A[i] = Ln[i];
	for (i = 32; i < 64; ++i)  A[i] = rn[i - 32];
	return(0);
}

/**********************************************************************/

int pv_f(int i, unsigned char rn_ln[32+1], unsigned char X[64+1])
{
   unsigned char E[64+1], IKey[64+1], Y[64+1], R, K, J, JJ;

   for(JJ=0;JJ<32;++JJ) E[JJ] = rn_ln[JJ];
   pv_transpose ( E , tab_etr , 48 );
   memcpy( IKey , i_key[i] , 64 );
   for (J = 0; J < 48; ++J) 
	   Y[J] = ((E[J] + IKey[J]) == 1);
   for(K=1;K<=8;++K) {
      R =    32 * Y [6 * K - 6]  +  16 * Y [6 * K - 1]
          +  8 * Y [6 * K - 5]  +   4 * Y [6 * K - 4]
          +  2 * Y [6 * K - 3]  +       Y [6 * K - 2]+1 ;
		X [4 * K - 4] = ( pv_odd ( S [K-1][R-1] >> 3 ));
		X [4 * K - 3] = ( pv_odd ( S [K-1][R-1] >> 2 ));
		X [4 * K - 2] = ( pv_odd ( S [K-1][R-1] >> 1 ));
		X [4 * K - 1] = ( pv_odd ( S [K-1][R-1]      ));
   }
   pv_transpose(X, tab_ptr, 32);
   return(0);
}

/**********************************************************************/

int pv_binary(unsigned char var_dec_r[8 + 1], unsigned char array_bin_r[64 + 1]) {
	unsigned char i;
	unsigned char j;
	unsigned char k;
	unsigned char S[9];

	k = 0;
	for (i = 0; i < 8; ++i) {
		pv_byte_bin(var_dec_r[i], S);
		for (j = 0; j < 8; ++j) {
			array_bin_r[k] = S[j] - 48;
			++k;
		}
	}
	return(0);
}

/**********************************************************************/

int pv_binary_1(unsigned char array_bin_r[64 + 1], unsigned char var_dec_r[8 + 1]) {
	unsigned char i;
	unsigned char j;
	unsigned char k;
	unsigned char S[9];
	
	k = 0;
	for (i = 0; i < 8; ++i) {
		S[8] = 0;
		for (j = 0; j < 8; ++j) {
			S[j] = array_bin_r[k] + 48;
			++k;
		}
		var_dec_r[i] = pv_bin_byte(S);
	}
	return(0);
}

/**********************************************************************/

int pv_hexa_decimal(unsigned char var_dec_r[8 + 1], unsigned char var_hex_r[16 + 1]) {
	unsigned char Arr[16 + 1];
	unsigned char i;
	unsigned char temp;
	
	strcpy((char *)Arr, "0123456789ABCDEF");
	
	for (i = 0; i < 8; ++i) {
		var_hex_r[i * 2 + 0] = Arr[var_dec_r[i] >> 4]; /* Div */
		temp = var_dec_r[i];
		var_hex_r[i * 2 + 1] = Arr[temp - 16 * (temp >> 4)]; /* Mod */
	}
	return(0);
}

/**********************************************************************/

int pv_hexa_decimal_1(unsigned char var_hex_r[16 + 1], unsigned char var_dec_r[8 + 1]) {
	unsigned char i;
	unsigned char temp_str[3];

	for (i = 0; i < 8; ++i) {

		temp_str[0] = var_hex_r[i * 2 + 0];
		temp_str[1] = var_hex_r[i * 2 + 1];
		temp_str[2] = '\0';
		var_dec_r[i] = pv_hexa_byte(temp_str);
	}
	return(0);
}

/**********************************************************************/

int pv_des_bin(int funct, unsigned char plain_text[64 + 1], unsigned char Key[64 + 1], unsigned char cipher_text[64 + 1]) {
	unsigned char cmpt;
	unsigned char i;
	unsigned char j;
	unsigned char A[64 + 1];
	//unsigned char  B[64+1];
	unsigned char X[64 + 1];
	unsigned char buff[32 + 1];

	memcpy(S, tab_s, 512);
	memcpy(rots, tab_rots, 16);
	memcpy(A, plain_text, 64);
	pv_transpose(A, tab_initial_tr, 64);
	pv_transpose(Key, tab_key_tr1, 56);
	pv_calcul_i_key(Key);
	pv_split(rn, Ln, A);
	cmpt = 0;
	if (funct == -1)
		i = 15;
	else i = 0;
	while (cmpt < 16) {
		memcpy(buff, rn, 32);
		pv_f(i, rn, X);
		for (j = 0; j < 32; ++j) rn[j] = ((Ln[j] + X[j]) == 1);
		memcpy(Ln, buff, 32);
		++cmpt;
		if (funct == -1)
			--i;
		else ++i;
	}
	pv_expand(A, rn, Ln);
	pv_transpose(A, tab_swap, 64);
	pv_transpose(A, tab_final_tr, 64);
	memcpy(cipher_text, A, 64);
	return (0);
}

/**********************************************************************/

int pv_des_chr(int funct, unsigned char plain_text[8 + 1], unsigned char Key[8 + 1], unsigned char cipher_text[8 + 1]) {
	unsigned char P[64 + 1];
	unsigned char K[64 + 1];
	unsigned char C[64 + 1];

	pv_binary(plain_text, P);
	pv_binary(Key, K);
	pv_des_bin(funct, P, K, C);
	pv_binary_1(C, cipher_text);
	return(0);
}

/**********************************************************************/

int pv_des_hex(int  funct, unsigned char plain_text[16 + 1], unsigned char Key[16 + 1], unsigned char cipher_text[16 + 1]) {
	unsigned char P[8 + 1];
	unsigned char K[8 + 1];
	unsigned char C[8 + 1];

	pv_hexa_decimal_1(plain_text, P);

	pv_hexa_decimal_1(Key, K);
	pv_des_chr(funct, P, K, C);
	pv_hexa_decimal(C, cipher_text);
	return(0);
}

/**********************************************************************/

int pv_des(int funct, unsigned char Format, unsigned char plain_text[64 + 1], unsigned char Key[64 + 1], unsigned char cipher_text[64 + 1]) {
	/* ^ B = Binary      */
	/*   H = Hexadecimal */
	/*   C = Character   */

	switch (Format) {
	case 'H':
	case 'h':
		pv_des_hex(funct, plain_text, Key, cipher_text);
		break;
	case 'B':
	case 'b':
		pv_des_bin(funct, plain_text, Key, cipher_text);
		break;
	default:
		pv_des_chr(funct, plain_text, Key, cipher_text);
	}
	return(0);
}

/**********************************************************************/

/**********************************************************************/

int pv_decrypt_hex(unsigned char Source[], unsigned char Key[]) {
	pv_des(-1, 'H', Source, Key, Source);
	return(0);
}

int pv_encrypte_hex(unsigned char Source[], unsigned char Key[]) {
	pv_des(1, 'H', Source, Key, Source);
	return(0);
}

/**********************************************************************/

int des_encrypte(unsigned char Source[], unsigned char Key[]) {
	pv_des(1, 'H', Source, Key, Source);
	return(0);
}

int des_decrypte(unsigned char Source[], unsigned char Key[]) {
	pv_des(-1, 'H', Source, Key, Source);
	return(0);
}

/**********************************************************************/

int pv_kcv_hex(unsigned char Source[]) {
	unsigned char t_key[16];

	memset(t_key, '0', 16);
	pv_des(1, 'H', Source, t_key, Source);
	return(0);
}

/**********************************************************************/

int pv_kcv(unsigned char Source[]) {
	unsigned char t_key[8];

	memset(t_key, 0, 8);
	pv_des(1, 'C', Source, t_key, Source);
	return(0);
}

/**********************************************************************/

int pv_kcv_1(unsigned char *Source) {
	unsigned char t_key[8];

	memset(t_key, 0, 8);
	pv_des(-1, 'C', Source, t_key, Source);
	return(0);
}

char pv_decomp_f(char w) {
	if ((0 <= w) && (w <= 9)) {
		return (w + 0x30);
	}
	return (w + 0x37);
}


/******************************************************************************/
void pv_decomp(char x, char *r) {
	*(r + 1) = pv_decomp_f(x & 0x0F);
	*r = pv_decomp_f((x & 0xF0) >> 4);
}


/******************************************************************************/
void pv_decomp_all(char A[8], char B[16]) {
	int i;

	for (i = 0; i < 8; i++) pv_decomp(A[i], B + (2 * i));
}

/******************************************************************************/

void pv_decimalisation(char table_decimalisation[17], char cle[17]) {
	int i;
	int indice_decimal;

	for (i = 0; i < 16; i++) {
		if (cle[i] > 0x39) indice_decimal = cle[i] - 0x41 + 10;
		else indice_decimal = cle[i] - 0x30;
		cle[i] = table_decimalisation[indice_decimal];
	}
}

/******************************************************************************/

unsigned char pv_comp_g(unsigned char w) {
	if ((w >= '0') && (w <= '9')) return(w - 0x30);
	return(w - 0x37);
}


/******************************************************************************/
void pv_comp(unsigned char *x, unsigned char *r) {
	*r = pv_comp_g(x[1]) + (16 * pv_comp_g(x[0]));
}


/******************************************************************************/
void pv_comp_all(unsigned char A[16], unsigned char B[8]) {
	int i;

	for (i = 0; i < 8; i++) pv_comp(A + (2 * i), (B + i));
}


/******************************************************************************/
void pv_x_or(unsigned char* entre1, unsigned char* entre2, unsigned char* sortie) {
	int i;
	unsigned char Entree1[8];
	unsigned char Entree2[8];
	unsigned char Sortie[8];

	pv_comp_all(entre1, Entree1);
	pv_comp_all(entre2, Entree2);
	for (i = 0; i < 8; i++) *(Sortie + i) = *(Entree1 + i) ^ *(Entree2 + i);
	pv_decomp_all((char *)Sortie, (char *)sortie);
}

/******************************************************************************/
void pv_numeric_extract(char *entree, char *sortie) {
	int i, j;

	i = 0;
	j = 0;

	memset(sortie, 0, 17);
	for (i = 0; i < 16; i++) {
		if (!isdigit(entree[i])) continue;
		sortie[j] = entree[i];
		j++;
	}
}

bool pv_calculate_mac(unsigned char* tak_lmk, int data_len, unsigned char* data, unsigned char* error_code, unsigned char* mac) {
	unsigned char*   expanded_data = (unsigned char*)des_expand_pool_malloc(2048u);
	unsigned char*   lmk = (unsigned char*)des_block_pool_malloc(16u);
	unsigned char*   tak = (unsigned char*)des_block_pool_malloc(16u);
	unsigned char*   entree1 = (unsigned char*)des_block_pool_malloc(16u);
	unsigned char*   entree2 = (unsigned char*)des_block_pool_malloc(16u);
	unsigned char*   sortie1 = (unsigned char*)des_block_pool_malloc(16u);
	unsigned char*   sortie2 = (unsigned char*)des_block_pool_malloc(16u);
	int setlen = 16;
	int             offset, cpt;

	//sprintf(detail, "Start CalculMac(%.16s, %d, %.40s)", tak_lmk, data_len, data);

	/*  INITIALISATION DES BUFFERS  */
	memset(expanded_data, 0, sizeof(expanded_data));
	memset(lmk, 0, sizeof(lmk));
	memset(tak, 0, sizeof(tak));
	memset(entree1, 0, sizeof(entree1));
	memset(entree2, 0, sizeof(entree2));
	memset(sortie1, 0, sizeof(sortie1));
	memset(sortie2, 0, sizeof(sortie2));
	offset = 0;


	memcpy(tak, tak_lmk, 16);

	memset(entree1, '0', sizeof(entree1));
	memset(entree2, '0', sizeof(entree2));
	memset(sortie1, 0, sizeof(sortie1));
	memset(sortie2, 0, sizeof(sortie2));

	/* SPEP 0 : DATA EXPAND */
	for (cpt = 0; cpt < data_len; cpt++)
		sprintf((char *)expanded_data + cpt * 2, "%02X", data[cpt]);

	/* STEP 1 : ENCRYPTION DES 16 PREMIERS BYTES */
	memcpy(entree1, expanded_data, (data_len * 2 < 16 ? data_len * 2 : 16));
	pv_des(1, 'H', entree1, tak, sortie1);
	memcpy(entree1, sortie1, 16);

	for (cpt = 16; cpt < data_len * 2; cpt += 16) {
		memset(entree2, '0', setlen);
		memset(sortie1, 0, setlen);
		memset(sortie2, 0, setlen);

		memcpy(entree2, expanded_data + cpt, (data_len * 2 - cpt < 16 ? data_len * 2 - cpt : 16));

		/* STEP 2 : XOR AVEC LES 16 SUIVANT */
		pv_x_or(entree1, entree2, sortie1);

		/* STEP 3 : ENCRYPTION DU RESULTAT */
		pv_des(1, 'H', sortie1, tak, sortie2);

		memcpy(entree1, sortie2, 16);

	}

	/*  STEP 5 : DECIMALISATION */
	/* PAS DE DECIMALIZATION ***************
	memset(sortie1, 0, sizeof(sortie1));
	for(cpt = 0; cpt < 16; cpt ++)
	   if(entree1[cpt] >= (unsigned char)'0'
	   && entree1[cpt] <= (unsigned char)'9'
		 )
		  sortie1[cpt] = entree1[cpt];
	   else
		  sortie1[cpt] = entree1[cpt] - (unsigned char)('A' - '0');

	***************************************/
	memcpy(sortie1, entree1, 16);

	/* STEP 6 : MAC */
	/* memcpy(mac, sortie1, 8); */
	memcpy(mac, sortie1, 16);

	sprintf((char *)error_code, "%.2s", "00");

	(void)des_expand_pool_free_ptr(expanded_data);
	(void)des_block_pool_free_ptr(lmk);
	(void)des_block_pool_free_ptr(tak);
	(void)des_block_pool_free_ptr(entree1);
	(void)des_block_pool_free_ptr(entree2);
	(void)des_block_pool_free_ptr(sortie1);
	(void)des_block_pool_free_ptr(sortie2);
	return true;
}
//ENCRYPT 8byte text//
void des_encrypt_pf(unsigned char* plainText, unsigned char* key, unsigned char* cipherText_Hex, bool PAD) { //ASCII painText to HEX cipher

	int len;
	unsigned char pt[8 + 1];
	unsigned char k[8 + 1];
	//unsigned char ct[8+1];

	unsigned char pt_hex[16 + 1];
	unsigned char k_hex[16 + 1];
	unsigned char ct_hex[16 + 1];

	memcpy(pt, plainText, 8);
	memcpy(k, key, 8);
	len = strlen((char*)plainText);

	pv_hexa_decimal(pt, pt_hex);  //source to Hex
	pv_hexa_decimal(k, k_hex);	  //key to Hex

	if (PAD) {
		switch (len) {
		case 0:
			memcpy(&pt_hex[0], "0808080808080808", 16);
			break;
		case 1:
			memcpy(&pt_hex[2], "07070707070707", 14);
			break;
		case 2:
			memcpy(&pt_hex[4], "060606060606", 12);
			break;
		case 3:
			memcpy(&pt_hex[6], "0505050505", 10);
			break;
		case 4:
			memcpy(&pt_hex[8], "04040404", 8);
			break;
		case 5:
			memcpy(&pt_hex[10], "030303", 6);
			break;
		case 6:
			memcpy(&pt_hex[12], "0202", 4);
			break;
		case 7:
			memcpy(&pt_hex[14], "01", 2);
			break;
		}
	}

	pv_des_hex(1, pt_hex, k_hex, ct_hex);  //ENCRYPTION

	memcpy(cipherText_Hex, ct_hex, 16);
}
//DECRYPT 16byte hex//
void des_decrypt_pf(unsigned char* cipherText_Hex, unsigned char* key, unsigned char* plainText, bool PAD) { //HEX cipher to ASCII plainText
	int len;
	unsigned int i;
	char padrmv[2 + 1];

	unsigned char pt[8 + 1];
	unsigned char k[8 + 1];
	//unsigned char ct[8+1];

	unsigned char pt_hex[16 + 1];
	unsigned char k_hex[16 + 1];
	unsigned char ct_hex[16 + 1];

	memcpy(ct_hex, cipherText_Hex, 16);
	memcpy(k, key, 8);
	memset(pt_hex, 0, sizeof(pt_hex));


	for (i = 0; i < strlen((char*)ct_hex); i++) //to uppercase
		ct_hex[i] = toupper(ct_hex[i]);

	pv_hexa_decimal(k, k_hex);	  //key to Hex

	pv_des_hex(-1, ct_hex, k_hex, pt_hex);  //DECRYPTION

	if (PAD) {
		memcpy(&padrmv[0], &pt_hex[14], 2);

		if (!strcmp(padrmv, "01"))
			len = 7;
		else if (!strcmp(padrmv, "02"))
			len = 6;
		else if (!strcmp(padrmv, "03"))
			len = 5;
		else if (!strcmp(padrmv, "04"))
			len = 4;
		else if (!strcmp(padrmv, "05"))
			len = 3;
		else if (!strcmp(padrmv, "06"))
			len = 2;
		else if (!strcmp(padrmv, "07"))
			len = 1;
		else if (!strcmp(padrmv, "08"))
			len = 0;
		else
			len = 8;
	}
	else
		len = 8;

	pv_hexa_decimal_1(pt_hex, pt);  //source to Ascii

	memcpy(plainText, pt, len);
}
//FULL DECRYPTION//
void des_decrypt_pf_full(char* _cipher, char* _key, char* _fulltext, bool PAD) {//HEX cipher to ASCII plainText
	int i = 0;
	int len;
	int n_pt;
	char plaintext[8 + 1] = { 0 };
	char ciphertext[16] = { 0 };
	char* p;

	//for encryption
	char fulltext[4096] = { 0 }; //1024
	char key[8 + 1] = { 0 };
	char cipher[4096] = { 0 };  //1024

	strcpy(_fulltext, "");
	len = strlen(_cipher);

	memcpy(cipher, _cipher, len);
	memcpy(key, _key, 8);

	if (len > 16) {
		p = cipher;

		n_pt = len / 16;
		while (n_pt != 0) {
			for (i = 0; i < 16; i++)
				ciphertext[i] = *p++;

			//NOTE: array len must be declared before passing to function!
			memset(plaintext, 0, sizeof(plaintext));
			des_decrypt_pf((unsigned char *)ciphertext, (unsigned char *)key, (unsigned char *)plaintext, PAD);

			/*
			DEBUG("Decrypted Message");
			DEBUG(plaintext);
			DEBUG("len");
			DEBUGDWORD(strlen(plaintext));
			*/
			strcat(fulltext, plaintext);

			n_pt--;
		}
	}
	else
		des_decrypt_pf((uchar*)cipher, (uchar*)key, (uchar*)fulltext, PAD);

	len = strlen(fulltext);
	DEBUG("len");
	DEBUGDWORD(len);
	memcpy(_fulltext, fulltext, len);
}
//FULL ENCRYPTION//
void des_encrypt_pf_full(char* _fulltext, char* _key, char* _cipher, bool PAD) {//ASCII painText to HEX cipher
	int i = 0;
	int j = 0;
	int len , clen;
	int n_pt;
	char fulltext[4096] = { 0 }; //1024
	char key[8 + 1] = { 0 };
	char cipher[4096] = { 0 };//1024

	char plaintext[8 + 1] = { 0 };
	char ciphertext[16 + 1] = { 0 };
	char* p;
	
	len = strlen(_fulltext);

	memcpy(fulltext, _fulltext, len);

	memcpy(key, _key, 8);
	
	if(len > 8) {
		p = fulltext;

		if (len % 8 == 0) {
			n_pt = len / 8;
		}
		else {
			n_pt = len / 8 + 1;
		}

		clen = 16 * (n_pt);
		
		while (n_pt != 0) {
			for (i = 0; i < 8; i++) {
				plaintext[i] = *p++;
			}

			memset(ciphertext, 0, sizeof(ciphertext));
			des_encrypt_pf((unsigned char *)plaintext, (unsigned char *)key, (unsigned char *)ciphertext, PAD);

			memcpy(&cipher[j], ciphertext, 16);

			/*
			sprintf(test , "%s" , cipher);
			DEBUG("Encrypted Message");
			DEBUG(test);
			*/
			j += 16;
			n_pt--;
		}
	} else {
		des_encrypt_pf((unsigned char *)fulltext, (unsigned char *)key, (unsigned char *)cipher, PAD);
		clen = 16;
	}
	DEBUG("clen");
	DEBUGDWORD(clen);
	
	memcpy(_cipher, cipher, clen);
}



/* PIN block encryption & hex helpers */

char common_int_to_hex(int num) {
    char sz[2] = {0};
    sprintf(sz, "%1.1X", num);
    return sz[0];
}
int common_hex_to_int(char c) {
    if (c >= 'A' && c <= 'F') {
        return (c + 10) - 'A';
    }
    else if (c >= 'a' && c <= 'f') {
        return (c + 10) - 'a';
    }
    else {
        return c - '0';
    }
}
void common_hex_string_to_binary(char* input, char* output, int inputlength) {
	int i;
	for (i = 0; i < inputlength; i += 2) {
		output[i >> 1] = (common_hex_to_int(input[i]) << 4) | common_hex_to_int(input[i + 1]);
	}
}
void hexstring_to_hex(char* hex_string, char* hex) {
	char temp[20 + 1] = { 0 };   //(maximum len of additional data)/2
	char* s = hex_string;
	char* p = temp;
	int i;
	int len;
	int it;
	int il;

	DEBUG(hex_string);
	len = strlen(hex_string);
	//DEBUg();
	//Hexstring to char Hex array
	for (i = 0; i < len / 2 /*sizeof(temp)/sizeof(*temp)*/; i++) {
		sscanf(s, "%2hhx", &temp[i]);
		s += 2;
	}

	//DEBUG("Convert");

	{
		/*
		char buff[1024];
		char slen[2], slencnv[8];
		//slen[0] = ((char*)&temp)[1];
		//slen[1] = ((char*)&temp)[0];
		bin2hex(slencnv, (byte*)slen, 2);
		PrnStr("%s\n", slencnv);
		bin2hex(buff, req->ptr, req->pos);
		*/
		//printform_PrePrint();
		//printform_PrintHeader();
		//strcpy(buffer, TR_CP1256("موجودی سوخت", "Device Type Rahan"));
		//printform_PrintField(TR("تغییر بستر ارتباطی", "Trace"), hex);
		//printer_PrintLine(temp, 'C');
	}


	//FIXING ��
	il = strlen(p);
	if (il > 40) {  //24
		il = 40; //24
	}

	for (it = 0; it < il; it++) {
		if (p[it] == 0xf2) {
			int it2;
			for (it2 = il; it2 > it; it2--) {
				p[it2] = p[it2 - 1];
			}
			p[it] = 0x91;
			p[++it] = 0xf3;
			il++;
		}
	}
	//DEBUG("len");
	//DEBUGDWORD(il);
	//DEBUG("to hex");
	//DEBUG(p);

	memcpy(hex, p, il);
}
void common_encrypt_pin(Transaction* pTranInfo) {
	char sz_f[16 + 1] = { 0 };
	char sz_temp[16 + 1] = { 0 };
	char sz_card_number[19 + 1] = { 0 };
	char sz_pan_to_xor[16 + 1] = { 0 };
	char *sep = NULL;
	unsigned char b_pan;
	unsigned char b_pin;
	int i;
	int pin_len;
	int keyLen;

	if (!pTranInfo) return;
	if (pTranInfo->c_iso_msg_type == isoManagement ||
		pTranInfo->c_iso_msg_type == isoVerify ||
		pTranInfo->c_iso_msg_type == isoReversal ||
		pTranInfo->c_iso_msg_type == isoVerifyCharge ||
		pTranInfo->c_iso_msg_type == isoReversalCharge ||
		pTranInfo->c_iso_msg_type == isoSale ||
		pTranInfo->c_iso_msg_type == isoSale) {
		return;
	}

	pin_len = (int)strlen(pTranInfo->encrypted_pin1);
	if (pin_len == 0 || pin_len >= 16) return;

	sep = strchr(pTranInfo->track2, '=');
	if (!sep) sep = strchr(pTranInfo->track2, 'D');
	if (!sep) return;

	memset(sz_f, 'F', 16);
	sz_f[16 - (pin_len + 2)] = '\0';
	sprintf(sz_temp, "%02d%s%s", pin_len, pTranInfo->encrypted_pin1, sz_f);
	strcpy(pTranInfo->encrypted_pin1, sz_temp);

	if ((sep - pTranInfo->track2) > 19 || (sep - pTranInfo->track2) < 13) return;
	strncpy(sz_card_number, pTranInfo->track2, (size_t)(sep - pTranInfo->track2));
	sz_card_number[sep - pTranInfo->track2] = '\0';

	strcpy(sz_pan_to_xor, "0000");
	strncat(sz_pan_to_xor, sz_card_number + strlen(sz_card_number) - 13, 12);

	for (i = 0; i < 16; i += 2) {
		b_pin = (unsigned char)((common_hex_to_int(pTranInfo->encrypted_pin1[i]) << 4) |
		                       (common_hex_to_int(pTranInfo->encrypted_pin1[i + 1]) & 0x0F));
		b_pan = (unsigned char)((common_hex_to_int(sz_pan_to_xor[i]) << 4) |
		                       (common_hex_to_int(sz_pan_to_xor[i + 1]) & 0x0F));
		b_pin ^= b_pan;
		pTranInfo->encrypted_pin1[i]     = common_int_to_hex(b_pin >> 4);
		pTranInfo->encrypted_pin1[i + 1] = common_int_to_hex(b_pin & 0x0F);
	}

	keyLen = (int)strlen(terminalConfig.transactionSetting.pin_block_key);
	if (keyLen > 16) {
		char k1[16 + 1] = { 0 };
		char k2[16 + 1] = { 0 };
		strncpy(k1, terminalConfig.transactionSetting.pin_block_key, 16);
		strncpy(k2, terminalConfig.transactionSetting.pin_block_key + 16, 16);
		des_encrypte((unsigned char *)pTranInfo->encrypted_pin1, (unsigned char *)k1);
		des_decrypte((unsigned char *)pTranInfo->encrypted_pin1, (unsigned char *)k2);
		des_encrypte((unsigned char *)pTranInfo->encrypted_pin1, (unsigned char *)k1);
	} else {
		des_encrypte((unsigned char *)pTranInfo->encrypted_pin1,
		             (unsigned char *)terminalConfig.transactionSetting.pin_block_key);
	}
}

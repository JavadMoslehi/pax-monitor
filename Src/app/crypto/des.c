#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"

#include "app/crypto/des.h"
#include "app/crypto/des_block.h"
#include "hps/encoding/hps_hex.h"
#include "hps/memory/hps_memory.h"
#include "hps/string/ascii.h"
#include "hps/string/cstr.h"
#include "hps/memory/hps_mempool.h"
HPS_BUFFER_POOL_DEFINE(des_expand_pool, 2048u, 2u)
HPS_BUFFER_POOL_DEFINE(des_block_pool, 16u, 16u)

hps_vec_storage(tab_initial_tr, unsigned char, 64) = {
   58 , 50 , 42 , 34 , 26 , 18 , 10 ,  2,
   60 , 52 , 44 , 36 , 28 , 20 , 12 ,  4,
   62 , 54 , 46 , 38 , 30 , 22 , 14 ,  6,
   64 , 56 , 48 , 40 , 32 , 24 , 16 ,  8,
   57 , 49 , 41 , 33 , 25 , 17 ,  9 ,  1,
   59 , 51 , 43 , 35 , 27,  19 , 11 ,  3,
   61 , 53 , 45 , 37 , 29 , 21 , 13 ,  5,
   63 , 55 , 47 , 39 , 31 , 23 , 15 ,  7
};

hps_vec_storage(tab_final_tr, unsigned char, 64) = {
   40 ,  8 , 48 , 16 , 56 , 24 , 64 , 32 ,
   39 ,  7 , 47 , 15 , 55 , 23 , 63 , 31 ,
   38 ,  6 , 46 , 14 , 54 , 22 , 62 , 30 ,
   37 ,  5 , 45 , 13 , 53 , 21 , 61 , 29 ,
   36 ,  4 , 44 , 12 , 52 , 20 , 60 , 28 ,
   35 ,  3 , 43 , 11 , 51 , 19 , 59 , 27 ,
   34 ,  2 , 42 , 10 , 50 , 18 , 58 , 26 ,
   33 ,  1 , 41 ,  9 , 49 , 17 , 57 , 25
};

hps_vec_storage(tab_swap, unsigned char, 64) = {
   33 , 34 , 35 , 36 , 37 , 38 , 39 , 40 ,
   41 , 42 , 43 , 44 , 45 , 46 , 47 , 48 ,
   49 , 50 , 51 , 52 , 53 , 54 , 55 , 56 ,
   57 , 58 , 59 , 60 , 61 , 62 , 63 , 64 ,
   1 ,  2 ,  3 ,  4 ,  5 ,  6 ,  7 ,  8 ,
   9 , 10 , 11 , 12 , 13 , 14 , 15 , 16 ,
   17 , 18 , 19 , 20 , 21 , 22 , 23 , 24 ,
   25 , 26 , 27 , 28 , 29 , 30 , 31 , 32    };

hps_vec_storage(tab_key_tr1, unsigned char, 64) = {
   57 , 49 , 41 , 33 , 25 , 17 ,  9 ,  1 ,
   58 , 50 , 42 , 34 , 26 , 18 , 10 ,  2 ,
   59 , 51 , 43 , 35 , 27 , 19 , 11 ,  3 ,
   60 , 52 , 44 , 36 , 63 , 55 , 47 , 39 ,
   31 , 23 , 15 ,  7 , 62 , 54 , 46 , 38 ,
   30 , 22 , 14 ,  6 , 61 , 53 , 45 , 37 ,
   29 , 21 , 13 ,  5 , 28 , 20 , 12 ,  4 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0    
};

hps_vec_storage(tab_key_tr2, unsigned char, 64) = {
   14 , 17 , 11 , 24 ,  1 ,  5 ,  3 , 28 ,
   15 ,  6 , 21 , 10 , 23 , 19 , 12 ,  4 ,
   26 ,  8 , 16 ,  7 , 27 , 20 , 13 ,  2 ,
   41 , 52 , 31 , 37 , 47 , 55 , 30 , 40 ,
   51 , 45 , 33 , 48 , 44 , 49 , 39 , 56 ,
   34 , 53 , 46 , 42 , 50 , 36 , 29 , 32 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0    };

hps_vec_storage(tab_etr, unsigned char, 64) = {
   32 ,  1 ,  2 ,  3 ,  4 ,  5 ,  4 ,  5 ,
   6 ,  7 ,  8 ,  9 ,  8 ,  9 , 10 , 11 ,
   12 , 13 , 12 , 13 , 14 , 15 , 16 , 17 ,
   16 , 17 , 18 , 19 , 20 , 21 , 20 , 21 ,
   22 , 23 , 24 , 25 , 24 , 25 , 26 , 27 ,
   28 , 29 , 28 , 29 , 30 , 31 , 32 ,  1 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0    };

hps_vec_storage(tab_ptr, unsigned char, 64) = {
   16 ,  7 , 20 , 21 , 29 , 12 , 28 , 17 ,
   1 , 15 , 23 , 26 ,  5 , 18 , 31 , 10 ,
   2 ,  8 , 24 , 14 , 32 , 27 ,  3 ,  9 ,
   19 , 13 , 30 ,  6 , 22 , 11 ,  4 , 25 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,
   0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0 ,  0    };

hps_vec_storage(tab_s, unsigned char, 512) = {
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

hps_vec_storage(tab_rots, unsigned char, 16) = {
   1 ,  1 ,  2 ,  2 ,  2 ,  2 ,  2 ,  2 ,
   1 ,  2 ,  2 ,  2 ,  2 ,  2 ,  2 ,  1
};


unsigned char S[8][64];

hps_vec_storage(rots, unsigned char, 16+1);

unsigned char i_key[16][64];

hps_vec_storage(rn, unsigned char, 32 + 1);
hps_vec_storage(Ln, unsigned char, 32 + 1);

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
	hps_vec_storage(hexa, unsigned char, 17);

	hps_cstr_copy_unbounded((char *)hexa, "0123456789ABCDEF");
	return((unsigned char)16 * (pv_pos(hexa, s[0])) + (pv_pos(hexa, s[1])));
}

/**********************************************************************/

int pv_transpose(unsigned char Data[64 + 1], unsigned char T[64 + 1], int n) {
	hps_vec_storage(X, unsigned char, 64 + 1);
	int i;
	hps_memcpy(X, Data, 64);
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
	hps_vec_storage(Key, unsigned char, 64 + 1);
	unsigned char i, j;

	hps_memcpy(Key, x_key, 64);
	for (i = 0; i <= 15; ++i) {
		for (j = 1; j <= rots[i]; ++j)
			pv_rotate(Key);
		hps_memcpy(i_key[i], Key, 64);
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
   hps_memcpy( IKey , i_key[i] , 64 );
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
	hps_vec_storage(S, unsigned char, 9);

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
	hps_vec_storage(S, unsigned char, 9);
	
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
	hps_vec_storage(Arr, unsigned char, 16 + 1);
	unsigned char i;
	unsigned char temp;
	
	hps_cstr_copy_unbounded((char *)Arr, "0123456789ABCDEF");
	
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
	hps_vec_storage(temp_str, unsigned char, 3);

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
	hps_vec_storage(A, unsigned char, 64 + 1);
	//unsigned char  B[64+1];
	hps_vec_storage(X, unsigned char, 64 + 1);
	hps_vec_storage(buff, unsigned char, 32 + 1);

	hps_memcpy(S, tab_s, 512);
	hps_memcpy(rots, tab_rots, 16);
	hps_memcpy(A, plain_text, 64);
	pv_transpose(A, tab_initial_tr, 64);
	pv_transpose(Key, tab_key_tr1, 56);
	pv_calcul_i_key(Key);
	pv_split(rn, Ln, A);
	cmpt = 0;
	if (funct == -1)
		i = 15;
	else i = 0;
	while (cmpt < 16) {
		hps_memcpy(buff, rn, 32);
		pv_f(i, rn, X);
		for (j = 0; j < 32; ++j) rn[j] = ((Ln[j] + X[j]) == 1);
		hps_memcpy(Ln, buff, 32);
		++cmpt;
		if (funct == -1)
			--i;
		else ++i;
	}
	pv_expand(A, rn, Ln);
	pv_transpose(A, tab_swap, 64);
	pv_transpose(A, tab_final_tr, 64);
	hps_memcpy(cipher_text, A, 64);
	return (0);
}

/**********************************************************************/

int pv_des_chr(int funct, unsigned char plain_text[8 + 1], unsigned char Key[8 + 1], unsigned char cipher_text[8 + 1]) {
	hps_vec_storage(P, unsigned char, 64 + 1);
	hps_vec_storage(K, unsigned char, 64 + 1);
	hps_vec_storage(C, unsigned char, 64 + 1);

	pv_binary(plain_text, P);
	pv_binary(Key, K);
	pv_des_bin(funct, P, K, C);
	pv_binary_1(C, cipher_text);
	return(0);
}

/**********************************************************************/

int pv_des_hex(int  funct, unsigned char plain_text[16 + 1], unsigned char Key[16 + 1], unsigned char cipher_text[16 + 1]) {
	hps_vec_storage(P, unsigned char, 8 + 1);
	hps_vec_storage(K, unsigned char, 8 + 1);
	hps_vec_storage(C, unsigned char, 8 + 1);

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
	hps_vec_storage(t_key, unsigned char, 16);

	hps_memset(t_key, '0', 16);
	pv_des(1, 'H', Source, t_key, Source);
	return(0);
}

/**********************************************************************/

int pv_kcv(unsigned char Source[]) {
	hps_vec_storage(t_key, unsigned char, 8);

	hps_memset(t_key, 0, 8);
	pv_des(1, 'C', Source, t_key, Source);
	return(0);
}

/**********************************************************************/

int pv_kcv_1(unsigned char *Source) {
	hps_vec_storage(t_key, unsigned char, 8);

	hps_memset(t_key, 0, 8);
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
	hps_vec_storage(Entree1, unsigned char, 8);
	hps_vec_storage(Entree2, unsigned char, 8);
	hps_vec_storage(Sortie, unsigned char, 8);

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

	hps_memset(sortie, 0, 17);
	for (i = 0; i < 16; i++) {
		if (!hps_ascii_is_digit(entree[i])) continue;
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
	int cpt;
	bool ok = false;

	//sprintf(detail, "Start CalculMac(%.16s, %d, %.40s)", tak_lmk, data_len, data);

	if (!tak_lmk || !error_code || !mac || !expanded_data || !lmk || !tak ||
	    !entree1 || !entree2 || !sortie1 || !sortie2 || data_len < 0 ||
	    hps_hex_encode(data, (size_t)data_len, (char *)expanded_data, 2048U) != HPS_OK) {
		goto cleanup;
	}

	/*  INITIALISATION DES BUFFERS  */
	hps_memset(lmk, 0, sizeof(lmk));
	hps_memset(tak, 0, sizeof(tak));
	hps_memset(entree1, 0, sizeof(entree1));
	hps_memset(entree2, 0, sizeof(entree2));
	hps_memset(sortie1, 0, sizeof(sortie1));
	hps_memset(sortie2, 0, sizeof(sortie2));


	hps_memcpy(tak, tak_lmk, 16);

	hps_memset(entree1, '0', sizeof(entree1));
	hps_memset(entree2, '0', sizeof(entree2));
	hps_memset(sortie1, 0, sizeof(sortie1));
	hps_memset(sortie2, 0, sizeof(sortie2));

	/* STEP 1 : ENCRYPTION DES 16 PREMIERS BYTES */
	hps_memcpy(entree1, expanded_data, (data_len * 2 < 16 ? data_len * 2 : 16));
	pv_des(1, 'H', entree1, tak, sortie1);
	hps_memcpy(entree1, sortie1, 16);

	for (cpt = 16; cpt < data_len * 2; cpt += 16) {
		hps_memset(entree2, '0', setlen);
		hps_memset(sortie1, 0, setlen);
		hps_memset(sortie2, 0, setlen);

		hps_memcpy(entree2, expanded_data + cpt, (data_len * 2 - cpt < 16 ? data_len * 2 - cpt : 16));

		/* STEP 2 : XOR AVEC LES 16 SUIVANT */
		pv_x_or(entree1, entree2, sortie1);

		/* STEP 3 : ENCRYPTION DU RESULTAT */
		pv_des(1, 'H', sortie1, tak, sortie2);

		hps_memcpy(entree1, sortie2, 16);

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
	hps_memcpy(sortie1, entree1, 16);

	/* STEP 6 : MAC */
	/* memcpy(mac, sortie1, 8); */
	hps_memcpy(mac, sortie1, 16);

	hps_memcpy(error_code, "00", sizeof("00"));
	ok = true;

cleanup:

	(void)des_expand_pool_free_ptr(expanded_data);
	(void)des_block_pool_free_ptr(lmk);
	(void)des_block_pool_free_ptr(tak);
	(void)des_block_pool_free_ptr(entree1);
	(void)des_block_pool_free_ptr(entree2);
	(void)des_block_pool_free_ptr(sortie1);
	(void)des_block_pool_free_ptr(sortie2);
	return ok;
}
//ENCRYPT 8byte text//
void des_encrypt_pf(unsigned char* plainText, unsigned char* key, unsigned char* cipherText_Hex, bool PAD) { //ASCII painText to HEX cipher

	int len;
	hps_vec_storage(pt, unsigned char, 8 + 1);
	hps_vec_storage(k, unsigned char, 8 + 1);
	//unsigned char ct[8+1];

	hps_vec_storage(pt_hex, unsigned char, 16 + 1);
	hps_vec_storage(k_hex, unsigned char, 16 + 1);
	hps_vec_storage(ct_hex, unsigned char, 16 + 1);

	hps_memcpy(pt, plainText, 8);
	hps_memcpy(k, key, 8);
	len = hps_cstr_length((char*)plainText);

	pv_hexa_decimal(pt, pt_hex);  //source to Hex
	pv_hexa_decimal(k, k_hex);	  //key to Hex

	if (PAD) {
		switch (len) {
		case 0:
			hps_memcpy(&pt_hex[0], "0808080808080808", 16);
			break;
		case 1:
			hps_memcpy(&pt_hex[2], "07070707070707", 14);
			break;
		case 2:
			hps_memcpy(&pt_hex[4], "060606060606", 12);
			break;
		case 3:
			hps_memcpy(&pt_hex[6], "0505050505", 10);
			break;
		case 4:
			hps_memcpy(&pt_hex[8], "04040404", 8);
			break;
		case 5:
			hps_memcpy(&pt_hex[10], "030303", 6);
			break;
		case 6:
			hps_memcpy(&pt_hex[12], "0202", 4);
			break;
		case 7:
			hps_memcpy(&pt_hex[14], "01", 2);
			break;
		}
	}

	pv_des_hex(1, pt_hex, k_hex, ct_hex);  //ENCRYPTION

	hps_memcpy(cipherText_Hex, ct_hex, 16);
}
//DECRYPT 16byte hex//
void des_decrypt_pf(unsigned char* cipherText_Hex, unsigned char* key, unsigned char* plainText, bool PAD) { //HEX cipher to ASCII plainText
	int len;
	unsigned int i;
	hps_cstr_field(padrmv, 2);

	hps_vec_storage(pt, unsigned char, 8 + 1);
	hps_vec_storage(k, unsigned char, 8 + 1);
	//unsigned char ct[8+1];

	hps_vec_storage(pt_hex, unsigned char, 16 + 1);
	hps_vec_storage(k_hex, unsigned char, 16 + 1);
	hps_vec_storage(ct_hex, unsigned char, 16 + 1);

	hps_memcpy(ct_hex, cipherText_Hex, 16);
	hps_memcpy(k, key, 8);
	hps_zero_obj(pt_hex);


	for (i = 0; i < hps_cstr_length((char*)ct_hex); i++) //to uppercase
		ct_hex[i] = hps_ascii_toupper(ct_hex[i]);

	pv_hexa_decimal(k, k_hex);	  //key to Hex

	pv_des_hex(-1, ct_hex, k_hex, pt_hex);  //DECRYPTION

	if (PAD) {
		hps_memcpy(&padrmv[0], &pt_hex[14], 2);

		if (!hps_cstr_compare(padrmv, "01"))
			len = 7;
		else if (!hps_cstr_compare(padrmv, "02"))
			len = 6;
		else if (!hps_cstr_compare(padrmv, "03"))
			len = 5;
		else if (!hps_cstr_compare(padrmv, "04"))
			len = 4;
		else if (!hps_cstr_compare(padrmv, "05"))
			len = 3;
		else if (!hps_cstr_compare(padrmv, "06"))
			len = 2;
		else if (!hps_cstr_compare(padrmv, "07"))
			len = 1;
		else if (!hps_cstr_compare(padrmv, "08"))
			len = 0;
		else
			len = 8;
	}
	else
		len = 8;

	pv_hexa_decimal_1(pt_hex, pt);  //source to Ascii

	hps_memcpy(plainText, pt, len);
}
//FULL DECRYPTION//
void des_decrypt_pf_full(char* _cipher, char* _key, char* _fulltext, bool PAD) {//HEX cipher to ASCII plainText
	int i = 0;
	int len;
	int n_pt;
	hps_cstr_define(plaintext, 8);
	hps_cstr_define(ciphertext, 15);
	char* p;

	//for encryption
	hps_cstr_define(fulltext, 4095); //1024
	hps_cstr_define(key, 8);
	hps_cstr_define(cipher, 4095);  //1024

	hps_cstr_copy_unbounded(_fulltext, "");
	len = hps_cstr_length(_cipher);

	hps_memcpy(cipher, _cipher, len);
	hps_memcpy(key, _key, 8);

	if (len > 16) {
		p = cipher;

		n_pt = len / 16;
		while (n_pt != 0) {
			for (i = 0; i < 16; i++)
				ciphertext[i] = *p++;

			//NOTE: array len must be declared before passing to function!
			hps_zero_obj(plaintext);
			des_decrypt_pf((unsigned char *)ciphertext, (unsigned char *)key, (unsigned char *)plaintext, PAD);

			/*
			DEBUG("Decrypted Message");
			DEBUG(plaintext);
			DEBUG("len");
			DEBUGDWORD(strlen(plaintext));
			*/
			hps_cstr_append(fulltext, sizeof(fulltext), plaintext);

			n_pt--;
		}
	}
	else
		des_decrypt_pf((unsigned char*)cipher, (unsigned char*)key, (unsigned char*)fulltext, PAD);

	len = hps_cstr_length(fulltext);
	DEBUG("len");
	DEBUGDWORD(len);
	hps_memcpy(_fulltext, fulltext, len);
}
//FULL ENCRYPTION//
void des_encrypt_pf_full(char* _fulltext, char* _key, char* _cipher, bool PAD) {//ASCII painText to HEX cipher
	int i = 0;
	int j = 0;
	int len , clen;
	int n_pt;
	hps_cstr_define(fulltext, 4095); //1024
	hps_cstr_define(key, 8);
	hps_cstr_define(cipher, 4095);//1024

	hps_cstr_define(plaintext, 8);
	hps_cstr_define(ciphertext, 16);
	char* p;
	
	len = hps_cstr_length(_fulltext);

	hps_memcpy(fulltext, _fulltext, len);

	hps_memcpy(key, _key, 8);
	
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

			hps_zero_obj(ciphertext);
			des_encrypt_pf((unsigned char *)plaintext, (unsigned char *)key, (unsigned char *)ciphertext, PAD);

			hps_memcpy(&cipher[j], ciphertext, 16);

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
	
	hps_memcpy(_cipher, cipher, clen);
}



/* PIN block encryption & hex helpers */

char common_int_to_hex(int num) {
    hps_cstr_define(sz, 1);
    hps_cstr_format(sz, sizeof(sz), "%1.1X", num);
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
void hexstring_to_hex(char *hex_string, char *hex) {
    hps_vec_storage(bytes, uint8_t, 20);
    size_t i;
    size_t length = hps_cstr_length(hex_string) / 2U;

    if (length > sizeof(bytes) ||
        hps_hex_decode(hex_string, length * 2U, bytes, sizeof(bytes)) != HPS_OK) {
        return;
    }
    for (i = 0U; i < length && bytes[i] != 0U; ++i) {
        if (bytes[i] == 0xf2U) {
            *hex++ = (char)0x91U;
            *hex++ = (char)0xf3U;
        } else {
            *hex++ = (char)bytes[i];
        }
    }
}
void common_encrypt_pin(transaction_t *tr) {
    hps_vec_storage(block, uint8_t, 8);
    hps_vec_storage(key, uint8_t, 16) = { 0 };
    const char *separator;
    const char *digits;
    size_t i;
    size_t length;
    size_t key_len;
    char *pin;

    if (!tr || tr->c_iso_msg_type == isoManagement ||
        tr->c_iso_msg_type == isoVerify || tr->c_iso_msg_type == isoReversal ||
        tr->c_iso_msg_type == isoVerifyCharge || tr->c_iso_msg_type == isoReversalCharge ||
        tr->c_iso_msg_type == isoPurchaseConfirm || tr->c_iso_msg_type == isoPurchaseReversal) return;

    pin = tr->card.encrypted_pin;
    length = hps_cstr_length(pin);
    if (length < 4u || length > 12u) return;
    for (i = 0u; i < length; ++i) {
        if (pin[i] < '0' || pin[i] > '9') return;
    }
    separator = hps_cstr_find_char(tr->card.track2, '=');
    if (!separator) separator = hps_cstr_find_char(tr->card.track2, 'D');
    if (!separator || separator - tr->card.track2 < 13 || separator - tr->card.track2 > 19) return;
    digits = separator - 13;
    for (i = 0u; i < 12u; ++i) {
        if (digits[i] < '0' || digits[i] > '9') return;
    }
    key_len = hps_cstr_length(g_terminal_transaction_settings.pin_block_key);
    if ((key_len != 16u && key_len != 32u) ||
        hps_hex_decode(g_terminal_transaction_settings.pin_block_key, key_len, key, sizeof(key)) != HPS_OK) {
        hps_secure_zero(key, sizeof(key));
        return;
    }

    /* Format 0 uses a single length nibble and excludes the PAN check digit. */
    hps_memset(block, 0xff, sizeof(block));
    block[0] = (uint8_t)length;
    for (i = 0u; i < length; ++i) {
        unsigned int shift = (i % 2u == 0u) ? 4u : 0u;
        block[1u + i / 2u] ^= (uint8_t)((15u ^ (unsigned int)(pin[i] - '0')) << shift);
    }
    for (i = 0u; i < 6u; ++i) {
        block[i + 2u] ^= (uint8_t)(((digits[i * 2u] - '0') << 4) | (digits[i * 2u + 1u] - '0'));
    }
    des_encrypt_block(block, block, key);
    if (key_len == 32u) {
        des_decrypt_block(block, block, key + DES_BLOCK_BYTES);
        des_encrypt_block(block, block, key);
    }
    (void)hps_hex_encode(block, sizeof(block), pin, sizeof(tr->card.encrypted_pin));
    hps_secure_zero(block, sizeof(block));
    hps_secure_zero(key, sizeof(key));
}

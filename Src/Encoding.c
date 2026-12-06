#include "../Inc/Encoding.h"

char* encoding_iranSystem_separateLaChasban(char* const thisString) {
	char* p;
	int it = 0;
	int il = 0;

	p = thisString;
	il = strlen(p);

	if (il > 24) {
		il = 24;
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
	return p;
}


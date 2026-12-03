#include "ubox.h"
#include <stdio.h>

int main() {

	byte_t buf[32];
	lmm_t* lmm;

	mm_linit(&lmm,buf,32);

	char* a;

	mm_lalloc(&a,lmm,16);

	mem_copy(a,"Hello World",12);

	puts(a);
}

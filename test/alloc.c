#include <stdio.h>
#include "ubox.h"
#include <stdlib.h>
#include <string.h>

#define DMP(ptr,size) \
	for ( i = 0 ; i < size ; i++ ) { \
		if (( i % 8) == 0) puts(""); \
		printf(" %02x",ptr[i]); \
	}

int main() {
	int i;
	const char* err;
	char buf[64] = {0};
	lmm_t* pool;
	char* str = "Hello ubox";
	int len;

	if(!mm_linit(&pool,buf,64)) {
		printf("Error:\n");
		printf("size lmm: %d\n",(int)sizeof(lmm_t));
		exit(1);
	}

	str_length(&len,str,30);

	byte_t* s;
	if(!mm_lalloc(&s,pool,len)) {
		printf("Error: s\n");
		exit(1);
	}

	mem_copy(s,str,len);

	printf("str: %s\n",s);

	DMP(s,32);

	printf("\nre-print: %s\n",s);

	mm_lreset(pool);

	DMP(buf,64);
}

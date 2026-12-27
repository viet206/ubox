#include "ubox.h"
#include <stdio.h>
#include <string.h>

int main() {
	byte_t buf[16] = {0};
	lmm_t* l;

	printf("size buf: 16\n");

	if (!mm_linit(&l,buf,16)) {
		puts("Init Error");
		return 1;
	}

	byte_t* s1;
	if (!mm_lalloc(&s1,l,strlen("Hi"))) {
		puts("Alloc Error");
		return 1;
	}

	byte_t* s2;
	if (!mm_lalloc(&s2,l,strlen("World"))) {
		puts("S2 Error");
		return 1;
	}

	byte_t* s3;
	if (!mm_lalloc(&s3,l,strlen("Hello World"))) {
		puts("S3 Error");
		return 1;
	}

	mem_copy(s3,"Hello World",strlen("Hello World"));
	mem_copy(s1,"Hi",strlen("Hi"));
	mem_copy(s2,"World",strlen("World"));

	printf("s1: %s\n",s1);
	printf("s2: %s\n",s2);
	printf("s3: %s\n",s3);

	for ( int i = 0 ; i < 64 ; i++ ) {
		if (( i % 8 ) == 0 ) putchar('\n');
		printf("%02x ",buf[i]);
	}
}

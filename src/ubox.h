#ifndef MICRO_BOX_C_H
#define MICRO_BOX_C_H

#define UBOX_VERSION "0.1.0"

#define TRUE 1
#define FALSE 0
#define UBOX_NULL (void*)0

#define is_Align(ptr,num) ((ptr & (num - 1)) == 0)

typedef unsigned int uint_t;
typedef unsigned short uhalf_t;
typedef unsigned char byte_t;
typedef unsigned long long int ull_t;

typedef struct {
	uint_t cur;
	uint_t cap;
	byte_t cell[];
}lmm_t; // Linear Memory Manament type

typedef union {
	uhalf_t* h;
	byte_t* b;
	ull_t* ll;
	uint_t* u;
	char* c;
	lmm_t* lmm;
}ptr_t;

int mem_copy(byte_t* restrict dst,byte_t* restrict src,uint_t size);
int mem_clear(byte_t* restrict mem,uint_t size);
int str_to_int(int* restrict result,const char* const number,uint_t len);
int str_length(uint_t* restrict result,const char* const s,uint_t max_size);
int str_equal(const char* const dst,const char* const src,uint_t n);
int int_to_str(char* restrict buf,uint_t size,int number);

int mm_linit(lmm_t** restrict dst,char* buf,uint_t cap);
int mm_lalloc(byte_t** restrict dst,lmm_t* restrict mem,uint_t size);
int mm_srback(lmm_t* restrict buf,uint_t size);
int mm_lreset(lmm_t* mem);

#endif

#ifndef MICRO_BOX_C_H
#define MICRO_BOX_C_H

#define UBOX_VERSION "0.1.1"

#define TRUE 1
#define FALSE 0
#define UBOX_NULL (void*)0

#define is_Align(ptr,num) ((ptr & (num - 1)) == 0)

typedef unsigned int uint_t;
typedef unsigned short uhalf_t;
typedef unsigned char byte_t;
typedef unsigned long long int ull_t;

// Stack Memory Manament type
typedef struct {
	uint_t cur;
	uint_t cap;
	byte_t cell[];
}stack_mman_t;

typedef struct {
    uint_t size;
    uint_t pad;
    char* data;
}str_t;

typedef union {
	uhalf_t* h;
	byte_t* b;
	ull_t* ll;
	uint_t* u;
	char* c;
	stack_mman_t* lmm;
	void* v;
}ptr_t;

// For raw Data
int mem_copy(byte_t* dst,byte_t* src,uint_t size);
int mem_clear(byte_t* mem,uint_t size);

// For String
int string(stack_mman_t* mem,char* str);
int string_view(stack_mman_t* mem,char* str);

int str_range(uint_t* result,const char* s,uint_t max_size);
int str_equal(const char* dst,const char* src,uint_t n);
int str_concat(char* sd,char* sr);
int str_length(char* str);

// For Convert data
int str_to_int(int *result, const char *number, uint_t len);
int int_to_str(byte_t *buf, uint_t size, int number);

// For Stack Memory Manament
int smm_init(stack_mman_t** dst,char* buf,uint_t cap);
int smm_alloc(void** dst,stack_mman_t* mem,uint_t size);
int smm_rback(stack_mman_t* buf,uint_t size);
int smm_reset(stack_mman_t* mem);

#endif

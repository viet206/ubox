#ifndef MICRO_BOX
#define MICRO_BOX

/*
Ưu tiên đặt tên dài để dễ hiểu , nhưng không nên quá dài
- namespace_module_function_obj
Như:
- ubox_mem_copy_uint
*/

#define UBOX_VERSION "0.1.2"
#define UBOX_TRUE 1
#define UBOX_FALSE 0
#define UBOX_NULL (void*)0

typedef unsigned int ubox_uint;
typedef unsigned short ubox_uhalf;
typedef unsigned char ubox_byte;
typedef void* ubox_vptr;
typedef unsigned long ubox_ulong;

// Linear Memory Context
typedef struct {
	ubox_uint cap;
	ubox_uint cur;
	ubox_byte data[];
}linear_memctx;

typedef struct {
	ubox_uint len;
	ubox_uint obj_size; // dung lượng đã cấp phát cho obj này
	char* str;
}ubox_str;

typedef union {
	ubox_uint uint;
	ubox_byte byte;
	ubox_uhalf uhalf;
	ubox_ulong ulong;

	// Pointer
	ubox_vptr vptr;
	ubox_byte* byte_ptr;
	ubox_uhalf* uhalf_ptr;
	ubox_ulong* ulong_ptr;
}ubox_cast;

// ==========================================
// MEMORY API
// ==========================================
int ubox_mem_copy(ubox_vptr d,ubox_vptr s,ubox_uint size);

// ==========================================
// LINEAR ALLOCATOR API
// ==========================================
int ubox_lmc_init(
	linear_memctx** memctx,
	ubox_vptr buf,
	ubox_uint buf_size,
	ubox_uint obj_slot
);
int ubox_lmc_alloc(
	ubox_vptr* ptr,
	linear_memctx* memctx,
	ubox_uint size
);
int ubox_lmc_free(linear_memctx* memctx);
int ubox_lmc_destroy(linear_memctx* memctx);

// ==========================================
// STRING API
// ==========================================
int ubox_str_new();

#endif

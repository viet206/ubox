#include "ubox.h"
int smm_init(stack_mman_t** mem,char* buf,uint_t cap) {
	if ( !mem || !(*mem) ) return FALSE;
	if ( !buf ) return FALSE;

	*mem = (stack_mman_t*) buf;
	(*mem)->cap = cap - (uint_t)sizeof(stack_mman_t);
	(*mem)->cur = 0;

	return TRUE;
}

int mm_alloc(void** dst,stack_mman_t* mem,uint_t size) {
	if (!dst || !mem ) return FALSE;
	if (( mem->cur + size ) > mem->cap ) return FALSE;

	*dst = (void*)&mem->cell[mem->cur];
	mem->cur += size + 1;

	return TRUE;
}

// rback = rollback
int smm_rback(stack_mman_t* mem,uint_t size) {
    if ( size > mem->cur ) return FALSE;
	mem->cur -= size;
	return TRUE;
}

int mm_lreset(stack_mman_t* restrict mem) {
    if (!mem) return FALSE;
	mem->cur = 0;
	return TRUE;
}

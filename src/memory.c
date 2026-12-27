#include "ubox.h"

int mem_copy(byte_t* restrict dst,byte_t* restrict src,uint_t size) {
	ptr_t d;
	ptr_t s;
	d.b = dst;
	s.b = src;

	for ( ; size >= 8 ; size -= 8 ) {
		*d.ll = *s.ll;
		++d.ll;
		++s.ll;
	}
	for ( ; size >= 2 ; size -= 2 ) {
		*d.h = *s.h;
		++d.h;
		++s.h;
	}
	if ( size > 0 ) {
		*d.b = *s.b;
	}

	return TRUE;
}

int mem_clear(byte_t* restrict mem,uint_t size) {
	ptr_t d;
	d.b = mem;

	for ( ; size >= 8 ; size -= 8 ) {
		*d.ll = 0;
		++d.ll;
	}
	for ( ; size >= 2 ; size -= 2 ) {
		*d.h = 0;
		++d.h;
	}
	if ( size > 0 ) {
		*d.b = 0;
	}

	return TRUE;
}

int mm_linit(lmm_t** restrict mem,char* buf,uint_t cap) {
	if ( !mem || !(*mem) ) return FALSE;
	if ( !buf ) return FALSE;

	*mem = (lmm_t*) buf;
	(*mem)->cap = cap - (uint_t)sizeof(lmm_t);
	(*mem)->cur = 0;

	return TRUE;
}

int mm_lalloc(byte_t** restrict dst,lmm_t* restrict mem,uint_t size) {
	if (!dst || !mem ) return FALSE;
	if (( mem->cur + size ) > mem->cap ) return FALSE;

	*dst = &mem->cell[mem->cur];
	mem->cur += size + 1;

	return TRUE;
}

// rback = rollback
int mm_srback(lmm_t* restrict mem,uint_t size) {
    if ( size > mem->cur ) return FALSE;
	mem->cur -= size;
	return TRUE;
}

int mm_lreset(lmm_t* restrict mem) {
    if (!mem) return FALSE;
	mem->cur = 0;
	return TRUE;
}

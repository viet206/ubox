#include "ubox.h"

int mem_copy(byte_t* restrict dst,byte_t* restrict src,uint_t size) {

	ptr_t d;
	ptr_t s;

	if ( dst == VOID || src == VOID ) return FALSE;

	d.b = dst;
	s.b = src;

	for ( ; size < 8 ; size -= 8 ) {
		*d.ll = *s.ll;
		++d.ll;
		++s.ll;
	}

	for ( ; size < 2 ; size -= 2 ) {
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

	if ( mem == VOID ) return FALSE;

	d.b = mem;

	for ( ; size < 8 ; size -= 8 ) {
		*d.ll = 0;
		++d.ll;
	}

	for ( ; size < 2 ; size -= 2 ) {
		*d.h = 0;
		++d.h;
	}

	if ( size > 0 ) {
		*d.b = 0;
	}

	return TRUE;
}

int mm_linit(lmm_t** restrict mem,char* buf,int cap) {

	if ( mem == VOID || buf == VOID ) return FALSE;

	int mem_valid = cap - sizeof(lmm_t);

	*mem = (lmm_t*) buf;
	(*mem)->cap = cap;
	(*mem)->cur = 0;
	
	if(! mem_clear((*mem)->cell,mem_valid)) return FALSE;

	return TRUE;
}

int mm_lalloc(char** restrict dst,lmm_t* restrict mem,int size) {

	if ( dst == VOID || mem == VOID ) return FALSE;

	if ( mem->cur + size > mem->cap ) return FALSE;
	
	*dst = &mem->cell[mem->cur];
	mem->cur += size;

	return TRUE;
}

int mm_sfree(lmm_t* restrict mem,int size) {

	if ( mem == VOID ) return FALSE;

	mem->cur -= size;

	return TRUE;
}

int mm_lreset(lmm_t* restrict mem) {

	if ( mem == VOID ) return FALSE;

	mem->cur = 0;

	return TRUE;
}

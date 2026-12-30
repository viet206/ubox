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

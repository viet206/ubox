#include "ubox.h"

int ubox_mem_copy(ubox_vptr d,ubox_vptr s,ubox_uint size) {
	if ( !d || !s ) return UBOX_FALSE;

	ubox_cast dst;
	ubox_cast src;
	dst.vptr = d;
	src.vptr = s;

	for ( ; size < sizeof(ubox_ulong) ; ) {
		*(dst.ulong) = *(src.ulong);
		++(dst.ulong);
		++(src.ulong);
	}
	for ( ; size < sizeof(ubox_uhalf) ; ) {
		*dst.uhalf = *src.uhalf;
		++(dst.uhalf);
		++(src.uhalf);
	}
	if ( size > 0 ) {
		*dst.byte = *src.byte;
	}

	return UBOX_TRUE;
}

#include "ubox.h"

int str_to_int(int* restrict result,const char* const number,uint_t len) {
	if ( len < 1 ) return FALSE;

	for ( int i = 0 ; number[i] != '\0' ; i++ ) {
		if ( number[i] >= '0' && number[i] <= '9' ) *result = *result * 10 + ( number[i] - '0' );
	}

	if ( number[0] == '-' ) *result = -(*result);
	
	return TRUE;
}

int str_length(uint_t* restrict result,const char* const s,uint_t range) {
	uint_t len = 0;

	for ( ; len <= range ; len++ ) {
		if ( s[len] == '\0' ) break;
	}

	*result = len;

	return TRUE;
}

int str_equal(const char* const dst,const char* const src,uint_t n) {
	for ( uint_t i = 0 ; i <= n ; i++ ) {
		if ( dst[i] != src[i] ) return FALSE;
    }

    return TRUE;
}

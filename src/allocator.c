#include "ubox.h"

// =================================
// LINEAR ALLOCATOR CODE
// =================================
int ubox_lmc_init(linear_memctx **memctx, ubox_vptr buf, ubox_uint buf_size, ubox_uint obj_slot) {
    if ( !memctx || !(*memctx) || !buf ) return UBOX_FALSE;

    *memctx = (linear_memctx*) buf;
    (*memctx)->cap = buf_size - sizeof(linear_memctx);
    (*memctx)->cur = 0;

    return UBOX_TRUE;
}

int ubox_lmc_alloc(ubox_vptr *ptr, linear_memctx *memctx, ubox_uint size) {
    if (!ptr || !memctx ) return UBOX_FALSE;

    ubox_uint cur = memctx->cur;
    ubox_uint cap = memctx->cap;
    ubox_byte* data = memctx->data;

    *ptr = (ubox_vptr) &data[cur];
    ubox_mem_copy(&data[cur],&size,sizeof(ubox_uint));
    memctx->cur += size + sizeof(ubox_uint);

    return UBOX_TRUE;
}

int ubox_lmc_free(linear_memctx *memctx) {
	if ( !memctx ) return UBOX_FALSE;

	ubox_uint cur = memctx->cur;
	ubox_uint cap = memctx->cap;
	ubox_byte* data = memctx->data;
	ubox_uint free_size;

	free_size = *(ubox_uint*)(ubox_vptr)data[cur];
	memctx->cur -= free_size;

	return UBOX_TRUE;
}

#include <stdlib.h>   /* realloc, free */
#include <string.h>   /* memcpy */
#include "buf.h"

/* Make room for `extra` more bytes. */
slz_status slz_buf_reserve(slz_buf *b, size_t extra) {
    if (extra > SIZE_MAX - b->len) return SLZ_ERR_NOMEM;  /* len + extra wraps */
    size_t need = b->len + extra;
    if (need <= b->cap) return SLZ_OK;
    size_t ncap = b->cap ? b->cap : 256;
    while (ncap < need) {                           /* doubling: amortised O(1) */
        ncap = (ncap > SIZE_MAX / 2) ? need : ncap * 2;
    }
    uint8_t *n = realloc(b->data, ncap);            /* never assign directly! */
    if (!n) return SLZ_ERR_NOMEM;                   /* old block is still valid */
    b->data = n;
    b->cap  = ncap;
    return SLZ_OK;
}

slz_status slz_buf_append(slz_buf *b, const uint8_t *src, size_t n) {
    slz_status s = slz_buf_reserve(b, n);
    if (s != SLZ_OK) return s;
    if (n) memcpy(b->data + b->len, src, n);        /* n == 0: src may be NULL */
    b->len += n;
    return SLZ_OK;
}

slz_status slz_buf_push(slz_buf *b, uint8_t byte) {
    return slz_buf_append(b, &byte, 1);
}

void slz_buf_free(slz_buf *b) {
    free(b->data);
    b->data = NULL;
    b->len = b->cap = 0;
}
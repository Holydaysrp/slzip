#ifndef SLZ_BUF_H
#define SLZ_BUF_H

#include "slzip.h"   /* slz_buf, slz_status, slz_buf_free */

slz_status slz_buf_reserve(slz_buf *b, size_t extra);
slz_status slz_buf_append(slz_buf *b, const uint8_t *src, size_t n);
slz_status slz_buf_push(slz_buf *b, uint8_t byte);

#endif
#ifndef SLZIP_H
#define SLZIP_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
SLZ_OK = 0,
SLZ_ERR_NOMEM, /* malloc/realloc failed */
SLZ_ERR_IO, /* fread/fwrite failed */
SLZ_ERR_FORMAT, /* not an slzip file / unknown version */
SLZ_ERR_CORRUPT, /* data inconsistent, CRC mismatch */
SLZ_ERR_LIMIT /* output would exceed the caller's limit */
} slz_status;


typedef struct {
uint8_t *data;
size_t len; /* bytes in use */
size_t cap; /* bytes allocated */
} slz_buf; /* start with: slz_buf b = {0}; */


/* slz_buf is the growable buffer from the next chapter. The caller owns
it, starts it as {0}, and releases it with slz_buf_free() -- never
with free(), because only the library knows how it was allocated. */
void slz_buf_free(slz_buf *b);
slz_status slz_compress(const uint8_t *src, size_t src_len,
slz_buf *out, int level);
/* Stops with SLZ_ERR_LIMIT rather than produce more than max_out bytes. */
slz_status slz_decompress(const uint8_t *src, size_t src_len,
slz_buf *out, size_t max_out);

#endif
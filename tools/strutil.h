#ifndef SLZ_STRUTIL_H
#define SLZ_STRUTIL_H

/* Reverse the NUL-terminated string s in place. s must be writable. */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

void str_reverse(char *s);

// hex dump returns length of the path

void hex_dump(char *path, bool debug);

#endif
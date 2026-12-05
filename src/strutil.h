#ifndef SLZ_STRUTIL_H
#define SLZ_STRUTIL_H

/* Reverse the NUL-terminated string s in place. s must be writable. */

void str_reverse(char *s);

void hex_dump(char *path);

#endif
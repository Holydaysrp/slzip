#include "strutil.h"
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

void str_reverse(char *s) {
  size_t len = strlen(s);
  if (len == 0)
    return;

  size_t i = 0, j = len - 1;
  while (i < j) {
    char tmp = s[i];
    s[i++] = s[j];
    s[j--] = tmp;
  }
}

void hex_dump(char *path, bool debug) {

  FILE *f = fopen(path, "rb"); /* "b" matters on Windows */
  if (!f) {
    perror(path);
    return;
  }

  uint8_t chunk[16];
  size_t n, offset = 0;
  while ((n = fread(chunk, 1, sizeof chunk, f)) > 0) {
    if (debug) {
      printf("%08zx: ", offset);
      for (size_t i = 0; i < sizeof chunk; i++) {
        if (i < n)
          printf("%02x ", chunk[i]);
        else
          printf("   "); // pad a short last line
      }
    putchar('|');
    for (size_t i = 0; i < n; i++)
      putchar(isprint(chunk[i]) ? chunk[i] : '.');
    putchar('|');
    if (debug)
      putchar('\n');
    offset += n;

    }
  }
  if (ferror(f)) {
    perror("read");
    fclose(f);
    return;
  }
  fclose(f);
  return;
}
#include <stdint.h>
#include <stdio.h>
#include "strutil.h"

void hex_dump(char *path) {

  FILE *f = fopen(path, "rb"); /* "b" matters on Windows */
  if (!f) {
    perror(path);
    return;
  }
  
  uint8_t chunk[16];
  size_t n, offset = 0;
  while ((n = fread(chunk, 1, sizeof chunk, f)) > 0) {
    printf("%08zX: ", offset);
    for (size_t i = 0; i < n; i++)
      printf("%02X ", chunk[i]);
    putchar('\n');
    offset += n;
  }
  if (ferror(f)) {
    perror("read");
    fclose(f);
    return;
  }
  fclose(f);
  return;
}
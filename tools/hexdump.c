#include <stdint.h>
#include <stdio.h>

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s FILE\n", argv[0]);
    return 1;
  }
  FILE *f = fopen(argv[1], "rb"); /* "b" matters on Windows */
  if (!f) {
    perror(argv[1]);
    return 1;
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
    return 1;
  }
  fclose(f);
  return 0;
}
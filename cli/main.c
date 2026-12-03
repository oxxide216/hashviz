// TODO: accept command-line parameters

#include <stdio.h>

#define HASHVIZ_IMPLEMENTATION
#include "hashviz.h"

#define WIDTH               20
#define HEIGHT              20
#define HASH_LEN            16
#define MIN_NON_SPACE_VALUE 0.4

// Taken from https://stackoverflow.com/questions/30097953/ascii-art-sorting-an-array-of-ascii-characters-by-brightness-levels-c-c
static char charmap[] = "$@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/\\|()1{}[]?-_+~<>i!lI;:,\"^`'.";
static int charmap_len = sizeof(charmap) - 1;

int main(void) {
  unsigned char hash[HASH_LEN];

  FILE *file = fopen("/dev/urandom", "rb");
  if (!file) {
    fprintf(stderr, "[ERROR] Could not open /dev/urandom for reading\n");
    return 1;
  }
  fread(hash, 1, HASH_LEN, file);
  fclose(file);

  float field[WIDTH * HEIGHT];
  hv_visualize(field, WIDTH, HEIGHT, hash, HASH_LEN);

  putc('+', stdout);
  for (int x = 0; x < WIDTH * 2 + 1; ++x)
    putc('-', stdout);
  puts("+");
  for (int y = 0; y < HEIGHT; ++y) {
    putc('|', stdout);
    for (int x = 0; x < WIDTH; ++x) {
      float value = field[y * WIDTH + x];
      putc(' ', stdout);
      if (value < MIN_NON_SPACE_VALUE)
        putc(' ', stdout);
      else
        putc(charmap[(int) (value * (charmap_len - 1))], stdout);
    }
    puts(" |");
  }
  putc('+', stdout);
  for (int x = 0; x < WIDTH * 2 + 1; ++x)
    putc('-', stdout);
  fputs("+\n|\n+ ", stdout);
  for (int i = 0; i < HASH_LEN; ++i)
    printf("%02x", hash[i]);
  putc('\n', stdout);

  return 0;
}

#include <stdio.h>

#define HASHVIZ_IMPLEMENTATION
#include "hashviz.h"

#define DEFAULT_WIDTH               20
#define DEFAULT_HEIGHT              20
#define DEFAULT_HASH_LEN            16
#define DEFAULT_MIN_NON_SPACE_VALUE 0.4

// Taken from https://stackoverflow.com/questions/30097953/ascii-art-sorting-an-array-of-ascii-characters-by-brightness-levels-c-c
static char charmap[] = "$@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/\\|()1{}[]?-_+~<>i!lI;:,\"^`'.";
static int charmap_len = sizeof(charmap) - 1;

static void print_usage(FILE *stream, char *program_name) {
  fprintf(stream, "Usage: %s <flags>\n", program_name);
  fprintf(stream, "Flags:\n");
  fprintf(stream, "    -w        Width of the output image.\n");
  fprintf(stream, "    -h        Height of the output image.\n");
  fprintf(stream, "    -n        Seed length\n");
  fprintf(stream, "    -m        Minimal non-space value (rendering parameter)\n");
  fprintf(stream, "    -i        Input file (should be at least -n bytes long)\n");
  fprintf(stream, "    --help    Print this message and exit\n");
}


int main(int argc, char **argv) {
  unsigned int width = DEFAULT_WIDTH;
  unsigned int height = DEFAULT_HEIGHT;
  unsigned int hash_len = DEFAULT_HASH_LEN;
  float min_non_space_value = DEFAULT_MIN_NON_SPACE_VALUE;
  char *input_file_path = "/dev/urandom";

  for (int i = 1; i < argc; ++i) {
    if (strcmp(argv[i], "-w") == 0) {
      if (i + 1 >= argc) {
        print_usage(stderr, argv[0]);
        fprintf(stderr, "[ERROR] Flag %s requires an argument\n", argv[i]);
        return 1;
      }

      width = strtoul(argv[++i], NULL, 10);
    } else if (strcmp(argv[i], "-h") == 0) {
      if (i + 1 >= argc) {
        print_usage(stderr, argv[0]);
        fprintf(stderr, "[ERROR] Flag %s requires an argument\n", argv[i]);
        return 1;
      }

      height = strtoul(argv[++i], NULL, 10);
    } else if (strcmp(argv[i], "-n") == 0) {
      if (i + 1 >= argc) {
        print_usage(stderr, argv[0]);
        fprintf(stderr, "[ERROR] Flag %s requires an argument\n", argv[i]);
        return 1;
      }

      hash_len = strtoul(argv[++i], NULL, 10);
    } else if (strcmp(argv[i], "-m") == 0) {
      if (i + 1 >= argc) {
        print_usage(stderr, argv[0]);
        fprintf(stderr, "[ERROR] Flag %s requires an argument\n", argv[i]);
        return 1;
      }

      min_non_space_value = strtof(argv[++i], NULL);
    } else if (strcmp(argv[i], "-i") == 0) {
      if (i + 1 >= argc) {
        print_usage(stderr, argv[0]);
        fprintf(stderr, "[ERROR] Flag %s requires an argument\n", argv[i]);
        return 1;
      }

      input_file_path = argv[++i];
    } else if (strcmp(argv[i], "--help") == 0) {
      print_usage(stdout, argv[0]);
      return 0;
    } else {
      print_usage(stderr, argv[0]);
      fprintf(stderr, "[ERROR] Unknown flag: %s\n", argv[i]);
      return 1;
    }
  }

  unsigned char *hash = alloca(hash_len);

  FILE *file = fopen(input_file_path, "rb");
  if (!file) {
    fprintf(stderr, "[ERROR] Could not open %s for reading\n", input_file_path);
    return 1;
  }
  if (fread(hash, 1, hash_len, file) < hash_len) {
    fprintf(stderr, "[ERROR] Could read %u bytes of data from %s\n", hash_len, input_file_path);
    return 1;
  }
  fclose(file);

  float *field = alloca(width * height * sizeof(*field));
  hv_visualize(field, width, height, hash, hash_len);

  putc('+', stdout);
  for (unsigned int x = 0; x < width * 2 + 1; ++x)
    putc('-', stdout);
  puts("+");
  for (unsigned int y = 0; y < height; ++y) {
    putc('|', stdout);
    for (unsigned int x = 0; x < width; ++x) {
      float value = field[y * width + x];
      putc(' ', stdout);
      if (value < min_non_space_value)
        putc(' ', stdout);
      else
        putc(charmap[(unsigned int) (value * (charmap_len - 1))], stdout);
    }
    puts(" |");
  }
  putc('+', stdout);
  for (unsigned int x = 0; x < width * 2 + 1; ++x)
    putc('-', stdout);
  fputs("+\n|\n+ ", stdout);
  for (unsigned int i = 0; i < hash_len; ++i)
    printf("%02x", hash[i]);
  putc('\n', stdout);

  return 0;
}

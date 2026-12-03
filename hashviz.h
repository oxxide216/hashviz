#ifndef HASHVIZ_H
#define HASHVIZ_H

#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef HV_MAX_COMPLEXITY
#define HV_MAX_COMPLEXITY 1000
#endif

#ifndef HV_M
#define HV_M (180753461703409538569955888401376143893374420636291 * 223448862199)
#endif

#ifdef __cplusplus
extern "C" {
#endif

void hv_visualize(float *out, unsigned int width, unsigned int height,
                  unsigned char *seed, unsigned int len);

#ifdef __cplusplus
}
#endif

#endif // HASHVIZ_H

#ifdef HASHVIZ_IMPLEMENTATION

typedef enum {
  HVInstrKindConst = 0,
  HVInstrKindX,
  HVInstrKindY,
  HVInstrKindAdd,
  HVInstrKindSub,
  HVInstrKindMul,
  HVInstrKindDiv,
  HVInstrKindMod,
  HVInstrKindLerp,
  HVInstrKindNeg,
  HVInstrKindsCount,
} HVInstrKind;

typedef struct {
  HVInstrKind kind;
  float       arg;
} HVInstr;

typedef struct {
  HVInstr      *items;
  unsigned int  len, cap;
} HVProgram;

static unsigned long int hv_random_seed = 0;

// sdbm hash function
static unsigned long int hv_hash(unsigned char *value, unsigned int len) {
  unsigned long int result = 0;

  for (unsigned int i = 0; i < len; ++i)
    result = value[i] + (result << 6) + (result << 16) - result;

  return result;
}

// Stolen from https://github.com/kraj/musl/blob/kraj/master/src/prng/rand.c
static unsigned long int hv_random() {
  hv_random_seed = 6364136223846793005ULL * hv_random_seed + 1;;
  return hv_random_seed >> 33;
}

static void hv_program_init(HVProgram *program) {
  unsigned int amount = 1;

  for (unsigned int i = 0; i < amount; ++i) {
redo:
    HVInstr instr;
    instr.kind = hv_random() % HVInstrKindsCount;

    switch (instr.kind) {
    case HVInstrKindConst: {
      if (i < 3)
        goto redo;
      instr.arg = (float) hv_random() / RAND_MAX * 2.0 - 1.0;
    } break;

    case HVInstrKindX:
    case HVInstrKindY: {
      if (i < 3)
        goto redo;
    } break;

    case HVInstrKindAdd:
    case HVInstrKindSub:
    case HVInstrKindMul:
    case HVInstrKindDiv:
    case HVInstrKindMod: {
      if (amount >= HV_MAX_COMPLEXITY)
        goto redo;
      amount += 2;
    } break;

    case HVInstrKindLerp: {
      if (amount >= HV_MAX_COMPLEXITY)
        goto redo;
      amount += 3;
    } break;

    case HVInstrKindNeg: {
      if (amount >= HV_MAX_COMPLEXITY)
        goto redo;
      ++amount;
    } break;

    case HVInstrKindsCount: break;
    }

    if (program->cap <= program->len) {
      if (program->cap == 0)
        program->cap = 16;
      else
        while (program->cap <= program->len)
          program->cap *= 2;
      program->items =
        realloc(program->items, program->cap * sizeof(*program->items));
    }
    memmove(program->items + 1, program->items,
            program->len * sizeof(*program->items));
    program->items[0] = instr;
    ++program->len;
  }
}

static float hv_lerp(float a, float b, float t) {
  return a + (b - a) * t;
}

static float hv_program_eval(HVProgram *program, float x, float y) {
  float stack[1024];
  unsigned int stack_len = 0;

  for (unsigned int i = 0; i < program->len; ++i) {
    HVInstr *instr = program->items + i;

    switch (instr->kind) {
    case HVInstrKindConst: {
      stack[stack_len++] = instr->arg;
    } break;

    case HVInstrKindX: {
      stack[stack_len++] = x;
    } break;

    case HVInstrKindY: {
      stack[stack_len++] = y;
    } break;

    case HVInstrKindAdd: {
      --stack_len;
      stack[stack_len - 1] = stack[stack_len - 1] + stack[stack_len];
    } break;

    case HVInstrKindSub: {
      --stack_len;
      stack[stack_len - 1] = stack[stack_len - 1] - stack[stack_len];
    } break;

    case HVInstrKindMul: {
      --stack_len;
      stack[stack_len - 1] = stack[stack_len - 1] * stack[stack_len];
    } break;

    case HVInstrKindDiv: {
      --stack_len;
      if (stack[stack_len] == 0.0)
        stack[stack_len - 1] = (float) rand() / RAND_MAX;
      else
        stack[stack_len - 1] = stack[stack_len - 1] / stack[stack_len];
    } break;

    case HVInstrKindMod: {
      --stack_len;
      if (stack[stack_len] == 0.0)
        stack[stack_len - 1] = (float) rand() / RAND_MAX;
      else
        stack[stack_len - 1] = fmodf(stack[stack_len - 1], stack[stack_len]);
    } break;

    case HVInstrKindLerp: {
      stack_len -= 2;
      stack[stack_len - 1] = hv_lerp(stack[stack_len - 1],
                                     stack[stack_len],
                                     stack[stack_len + 1]);
    } break;

    case HVInstrKindNeg: {
      stack[stack_len - 1] = -stack[stack_len - 1];
    } break;

    case HVInstrKindsCount: break;
    }
  }

  return stack[0];
}

static void hv_program_destroy(HVProgram *program) {
  free(program->items);
}

void hv_visualize(float *out, unsigned int width, unsigned int height,
                  unsigned char *seed, unsigned int len) {
  hv_random_seed = hv_hash(seed, len);

  HVProgram program = {0};
  hv_program_init(&program);

  for (unsigned int y = 0; y < height; ++y) {
    for (unsigned int x = 0; x < width; ++x) {
      float value = hv_program_eval(&program,
                                    (float) x / (float) width,
                                    (float) y / (float) height);
      if (value < -1.0)
        value = -1.0;
      else if (value > 1.0)
        value = 1.0;
      out[y * width + x] = value * 0.5 + 0.5;
    }
  }

  hv_program_destroy(&program);
}

#endif // HASHVIZ_IMPLEMENTATION

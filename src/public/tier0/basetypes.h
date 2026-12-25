#pragma once

#include "tier0/platform.h"

typedef float vec_t;

typedef int qboolean;
typedef unsigned char byte;
typedef unsigned short word;

typedef struct color32_s {
  bool operator!=(const struct color32_s &other) const {
    return r != other.r || g != other.g || b != other.b || a != other.a;
  }

  byte r, g, b, a;
} color32;

#define FLOAT32_NAN_BITS (unsigned long)0x7FC00000 // not a number!
#define FLOAT32_NAN BitsToFloat(FLOAT32_NAN_BITS)

#define VEC_T_NAN FLOAT32_NAN

// FIXME: why are these here?  Hardly anyone actually needs them.
struct color24 {
  byte r, g, b;
};

struct colorVec {
  unsigned r, g, b, a;
};

#ifndef NOTE_UNUSED
#define NOTE_UNUSED(x) (void)(x) // for pesky compiler / lint warnings
#endif

struct vrect_t {
  int x, y, width, height;
  vrect_t *pnext;
};

//-----------------------------------------------------------------------------
// MaterialRect_t struct - used for DrawDebugText
//-----------------------------------------------------------------------------
struct Rect_t {
  int x, y;
  int width, height;
};

//-----------------------------------------------------------------------------
// Interval, used by soundemittersystem + the game
//-----------------------------------------------------------------------------
struct interval_t {
  float start;
  float range;
};

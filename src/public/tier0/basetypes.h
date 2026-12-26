#pragma once
#include "tier0/platform.h"

typedef float vec_t;

typedef struct color32_s
{
	bool operator!=( const struct color32_s &other ) const
	{
		return r != other.r || g != other.g || b != other.b || a != other.a;
	}

	byte r, g, b, a;
} color32;

typedef int qboolean;

struct colorVec
{
	unsigned r, g, b, a;
};

#define DECLARE_POINTER_HANDLE(name) struct name##__ { int unused; }; typedef struct name##__ *name

struct color24
{
	unsigned char r, g, b;
};

struct Rect_t
{
	int x, y;
	int width, height;
};

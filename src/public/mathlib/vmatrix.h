#pragma once

#include "mathlib/vector.h"

class VMatrix
{
public:
	VMatrix() = default;

	float *operator[]( int i )				{ return m[i]; }
	const float *operator[]( int i ) const	{ return m[i]; }

	vec_t m[4][4];
};

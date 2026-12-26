#pragma once
#include "tier0/basetypes.h"

class Vector4D
{
public:
	vec_t x, y, z, w;

	vec_t &operator[]( int i )				{ return ( &x )[i]; }
	const vec_t &operator[]( int i ) const	{ return ( &x )[i]; }
	vec_t *Base()							{ return &x; }
	const vec_t *Base() const				{ return &x; }
};

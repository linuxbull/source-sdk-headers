#pragma once
#include "tier0/basetypes.h"

class Quaternion;

class Vector
{
public:
	vec_t x, y, z;

	Vector() = default;
	Vector( vec_t X, vec_t Y, vec_t Z ) : x( X ), y( Y ), z( Z ) {}

	// User-provided in the original; affects how Vector is passed by value.
	Vector &operator=( const Vector &o ) { x = o.x; y = o.y; z = o.z; return *this; }

	vec_t operator[]( int i ) const	{ return ( &x )[i]; }
	vec_t &operator[]( int i )		{ return ( &x )[i]; }
};

class QAngle
{
public:
	vec_t x, y, z;

	QAngle() = default;
	QAngle( vec_t X, vec_t Y, vec_t Z ) : x( X ), y( Y ), z( Z ) {}

	QAngle &operator=( const QAngle &o ) { x = o.x; y = o.y; z = o.z; return *this; }

	vec_t operator[]( int i ) const	{ return ( &x )[i]; }
	vec_t &operator[]( int i )		{ return ( &x )[i]; }
};

class alignas( 16 ) VectorAligned : public Vector
{
public:
	VectorAligned() = default;
	VectorAligned( vec_t X, vec_t Y, vec_t Z ) : Vector( X, Y, Z ) {}
};

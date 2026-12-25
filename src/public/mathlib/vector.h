#pragma once
#include "tier0/basetypes.h"

class Quaternion
{
public:
	vec_t x, y, z, w;

	Quaternion() = default;
	Quaternion( vec_t ix, vec_t iy, vec_t iz, vec_t iw ) : x( ix ), y( iy ), z( iz ), w( iw ) {}
	void Init( vec_t ix = 0.0f, vec_t iy = 0.0f, vec_t iz = 0.0f, vec_t iw = 0.0f ) { x = ix; y = iy; z = iz; w = iw; }
};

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
	void Init( vec_t ix = 0.0f, vec_t iy = 0.0f, vec_t iz = 0.0f ) { x = ix; y = iy; z = iz; }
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
	void Init( vec_t ix = 0.0f, vec_t iy = 0.0f, vec_t iz = 0.0f ) { x = ix; y = iy; z = iz; }
};

class alignas( 16 ) VectorAligned : public Vector
{
public:
	VectorAligned() = default;
	VectorAligned( vec_t X, vec_t Y, vec_t Z ) : Vector( X, Y, Z ) {}
};

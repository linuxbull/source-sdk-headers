#pragma once
#include "basehandle.h"
#include "tier0/basetypes.h"
#include "mathlib/vector.h"

#define DECLARE_CLASS_NOBASE( className )	typedef className ThisClass;
#define DECLARE_CLASS( className, baseClassName ) \
	typedef baseClassName BaseClass; \
	typedef className ThisClass;

// Two vtable slots in every class that can be embedded as a network var.
#define DECLARE_CLASS_GAMEROOT( className, baseClassName )	DECLARE_CLASS( className, baseClassName )
#define DECLARE_EMBEDDED_NETWORKVAR() \
	virtual void NetworkStateChanged(); \
	virtual void NetworkStateChanged( void *pProp );

template< class Type, class Changer >
class CNetworkVarBase
{
public:
	const Type &Get() const			{ return m_Value; }
	operator const Type&() const	{ return m_Value; }
	const Type *operator->() const	{ return &m_Value; }
	const Type &operator=( const Type &val )	{ return m_Value = val; }

	Type m_Value;
};

template< class Type, class Changer >
class CNetworkColor32Base : public CNetworkVarBase< Type, Changer >
{
public:
	byte GetR() const { return this->m_Value.r; }
	byte GetG() const { return this->m_Value.g; }
	byte GetB() const { return this->m_Value.b; }
	byte GetA() const { return this->m_Value.a; }
};

template< class Type, class Changer >
class CNetworkVectorBase : public CNetworkVarBase< Type, Changer >
{
public:
	float GetX() const { return this->m_Value.x; }
	float GetY() const { return this->m_Value.y; }
	float GetZ() const { return this->m_Value.z; }
	float operator[]( int i ) const { return this->m_Value[i]; }
};

#define CNetworkVar( type, name ) \
	struct NetworkVar_##name {}; \
	CNetworkVarBase< type, NetworkVar_##name > name

#define CNetworkColor32( name ) \
	struct NetworkVar_##name {}; \
	CNetworkColor32Base< color32, NetworkVar_##name > name

#define CNetworkVector( name ) \
	struct NetworkVar_##name {}; \
	CNetworkVectorBase< Vector, NetworkVar_##name > name

#define CNetworkVarEmbedded( type, name ) \
	class NetworkVar_##name : public type {}; \
	NetworkVar_##name name;

class CBaseHandle;

template< class Type, class Changer >
class CNetworkHandleBase : public CNetworkVarBase< CBaseHandle, Changer >
{
};

#define CNetworkQAngle( name ) \
	struct NetworkVar_##name {}; \
	CNetworkVectorBase< QAngle, NetworkVar_##name > name

#define CNetworkHandle( type, name ) \
	struct NetworkVar_##name {}; \
	CNetworkHandleBase< type, NetworkVar_##name > name

#define CNetworkArray( type, name, count ) \
	struct NetworkVar_##name \
	{ \
		const type &operator[]( int i ) const { return m_Value[i]; } \
		type m_Value[count]; \
	}; \
	NetworkVar_##name name;

#define CNetworkString( name, length ) CNetworkArray( char, name, length )

#pragma once
#include "tier1/utlmemory.h"

struct base_vector_t
{
public:
	enum { IsUtlVector = true };
};

// Read-only accessors. Growing or shrinking needs the game's allocator.
template< class T, class A = CUtlMemory<T> >
class CUtlVector : public base_vector_t
{
public:
	T &operator[]( int i )				{ return m_Memory.Base()[i]; }
	const T &operator[]( int i ) const	{ return m_Memory.Base()[i]; }
	T *Base()							{ return m_Memory.Base(); }
	const T *Base() const				{ return m_Memory.Base(); }
	int Count() const					{ return m_Size; }

protected:
	A m_Memory;
	int m_Size;
#ifndef _X360
	T *m_pElements;
#endif
};

template< class T, size_t MAX_SIZE >
class CUtlVectorFixed : public CUtlVector< T, CUtlMemoryFixed<T, MAX_SIZE > >
{
};

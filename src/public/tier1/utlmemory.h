#pragma once
#include "tier0/platform.h"

template< class T, class I = int >
class CUtlMemory
{
public:
	struct Iterator_t { I index; };

	T *Base()						{ return m_pMemory; }
	const T *Base() const			{ return m_pMemory; }
	int NumAllocated() const		{ return m_nAllocationCount; }

protected:
	T *m_pMemory;
	int m_nAllocationCount;
	int m_nGrowSize;
};

template< typename T, size_t SIZE, int nAlignment = 0 >
class CUtlMemoryFixed
{
public:
	T *Base()				{ return (T*)(&m_Memory[0]); }
	const T *Base() const	{ return (const T*)(&m_Memory[0]); }

private:
	char m_Memory[ SIZE * sizeof( T ) + nAlignment ];
};

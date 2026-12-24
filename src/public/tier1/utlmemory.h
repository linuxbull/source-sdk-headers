#pragma once
#include "tier0/platform.h"

template< class T, class I = int >
class CUtlMemory
{
public:
	T *Base()						{ return m_pMemory; }
	const T *Base() const			{ return m_pMemory; }
	int NumAllocated() const		{ return m_nAllocationCount; }

protected:
	T *m_pMemory;
	int m_nAllocationCount;
	int m_nGrowSize;
};

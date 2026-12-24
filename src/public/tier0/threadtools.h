#pragma once
#include "tier0/platform.h"

#ifdef PLATFORM_64BITS
typedef uint64 ThreadId_t;
#else
typedef uint32 ThreadId_t;
#endif

class CThreadFastMutex
{
public:
	CThreadFastMutex() : m_ownerID( 0 ), m_depth( 0 ) {}

	ThreadId_t GetOwnerId() const	{ return m_ownerID; }
	int	GetDepth() const			{ return m_depth; }

private:
	volatile ThreadId_t m_ownerID;
	int				m_depth;
};

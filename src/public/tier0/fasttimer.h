#pragma once

#include "tier0/platform.h"

class CCycleCount
{
public:
	uint64 m_Int64;
};

class CFastTimer
{
private:
	CCycleCount m_Duration;
#ifdef DEBUG_FASTTIMER
	bool m_bRunning;
#endif
};

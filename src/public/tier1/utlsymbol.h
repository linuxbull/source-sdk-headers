#pragma once

#include "tier0/platform.h"

typedef unsigned short UtlSymId_t;

class CUtlSymbol
{
public:
	operator UtlSymId_t() const { return m_Id; }

protected:
	UtlSymId_t m_Id;
};

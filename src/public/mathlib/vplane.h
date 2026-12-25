#pragma once
#include "mathlib/vector.h"

class VPlane
{
public:
	Vector		m_Normal;
	vec_t		m_Dist;
};

#define FRUSTUM_NUMPLANES	6

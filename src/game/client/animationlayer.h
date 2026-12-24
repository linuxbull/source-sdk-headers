#pragma once
#include "rangecheckedvar.h"

class C_AnimationLayer
{
public:
	C_AnimationLayer();

	CRangeCheckedVar<int, -1, 65535, 0>	m_nSequence;
	CRangeCheckedVar<float, -2, 2, 0>	m_flPrevCycle;
	CRangeCheckedVar<float, -5, 5, 0>	m_flWeight;
	int		m_nOrder;
	CRangeCheckedVar<float, -50, 50, 1>		m_flPlaybackRate;
	CRangeCheckedVar<float, -2, 2, 0>		m_flCycle;
	float	m_flLayerAnimtime;
	float	m_flLayerFadeOuttime;
	float   m_flBlendIn;
	float   m_flBlendOut;
	bool    m_bClientBlend;
};

typedef C_AnimationLayer CAnimationLayer;

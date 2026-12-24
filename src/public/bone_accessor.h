#pragma once

class C_BaseAnimating;
struct matrix3x4_t;

class CBoneAccessor
{
public:
	CBoneAccessor();

private:
	const C_BaseAnimating *m_pAnimating;
	matrix3x4_t *m_pBones;
	int m_ReadableBones;
	int m_WritableBones;
};

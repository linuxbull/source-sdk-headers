#pragma once
#include "trace.h"

struct csurface_t
{
	const char	*name;
	short		surfaceProps;
	unsigned short	flags;
};

struct Ray_t
{
	VectorAligned  m_Start;
	VectorAligned  m_Delta;
	VectorAligned  m_StartOffset;
	VectorAligned  m_Extents;
	bool	m_IsRay;
	bool	m_IsSwept;
	void Init( Vector const& start, Vector const& end )
	{
		Init( start, end, Vector( 0, 0, 0 ), Vector( 0, 0, 0 ) );
		m_IsRay = true;
	}
	void Init( Vector const& start, Vector const& end, Vector const& mins, Vector const& maxs )
	{
		float flExtentsSqr = 0, flDeltaSqr = 0;
		for ( int i = 0; i < 3; ++i )
		{
			float flOffset = ( mins[i] + maxs[i] ) * 0.5f;
			m_Delta[i] = end[i] - start[i];
			m_Extents[i] = ( maxs[i] - mins[i] ) * 0.5f;
			m_Start[i] = start[i] + flOffset;
			m_StartOffset[i] = -flOffset;
			flDeltaSqr += m_Delta[i] * m_Delta[i];
			flExtentsSqr += m_Extents[i] * m_Extents[i];
		}
		m_IsSwept = ( flDeltaSqr != 0 );
		m_IsRay = ( flExtentsSqr < 1e-6 );
	}
};

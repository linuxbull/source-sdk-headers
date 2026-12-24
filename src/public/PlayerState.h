#pragma once
#include "mathlib/vector.h"
#include "networkvar.h"
#include "predictable_entity.h"

class CPlayerState
{
public:
	DECLARE_CLASS_NOBASE( CPlayerState );
	DECLARE_EMBEDDED_NETWORKVAR();

	virtual ~CPlayerState();

	CNetworkVar( bool, deadflag );
	QAngle		v_angle;

	DECLARE_PREDICTABLE();
};

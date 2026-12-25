#pragma once

#include "gamerules.h"
#include "multiplay_gamerules.h"

#define CTeamplayRules C_TeamplayRules

#define MAX_TEAMNAME_LENGTH	16
#ifndef MAX_TEAMS
#define MAX_TEAMS			32
#endif
#define TEAMPLAY_TEAMLISTLENGTH		MAX_TEAMS*MAX_TEAMNAME_LENGTH

class CTeamplayRules : public CMultiplayRules
{
public:
	DECLARE_CLASS( CTeamplayRules, CMultiplayRules );

	virtual int	 GetCaptureValueForPlayer( CBasePlayer *pPlayer );
	virtual bool TeamMayCapturePoint( int iTeam, int iPointIndex );
	virtual bool PlayerMayCapturePoint( CBasePlayer *pPlayer, int iPointIndex, char *pszReason = NULL, int iMaxReasonLength = 0 );
	virtual bool PlayerMayBlockPoint( CBasePlayer *pPlayer, int iPointIndex, char *pszReason = NULL, int iMaxReasonLength = 0 );

	virtual bool PointsMayBeCaptured( void );
	virtual void SetLastCapPointChanged( int iIndex );
};

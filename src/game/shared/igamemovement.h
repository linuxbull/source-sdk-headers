#pragma once
#include "mathlib/vector.h"
#include "basehandle.h"
#include "tier1/interface.h"

#if defined( CLIENT_DLL )
#define CBasePlayer C_BasePlayer
#endif
class CBasePlayer;
class IMoveHelper;

typedef CBaseHandle EntityHandle_t;

#define INTERFACENAME_GAMEMOVEMENT	"GameMovement001"

class CMoveData
{
public:
	bool			m_bFirstRunOfFunctions : 1;
	bool			m_bGameCodeMovedPlayer : 1;
	EntityHandle_t	m_nPlayerHandle;
	int				m_nImpulseCommand;
	QAngle			m_vecViewAngles;
	QAngle			m_vecAbsViewAngles;
	int				m_nButtons;
	int				m_nOldButtons;
	float			m_flForwardMove;
	float			m_flOldForwardMove;
	float			m_flSideMove;
	float			m_flUpMove;
	float			m_flMaxSpeed;
	float			m_flClientMaxSpeed;
	Vector			m_vecVelocity;
	QAngle			m_vecAngles;
	QAngle			m_vecOldAngles;
	float			m_outStepHeight;
	Vector			m_outWishVel;
	Vector			m_outJumpVel;
	Vector			m_vecConstraintCenter;
	float			m_flConstraintRadius;
	float			m_flConstraintWidth;
	float			m_flConstraintSpeedFactor;
	void			SetAbsOrigin( const Vector &vec );
	const Vector	&GetAbsOrigin() const;
private:
	Vector			m_vecAbsOrigin;
};
inline const Vector &CMoveData::GetAbsOrigin() const
{
	return m_vecAbsOrigin;
}

#if !defined( PLAYER_GETTING_STUCK_TESTING )
inline void CMoveData::SetAbsOrigin( const Vector &vec )
{
	m_vecAbsOrigin = vec;
}
#endif
class IGameMovement
{
public:
	virtual			~IGameMovement( void );
	virtual void	ProcessMovement( CBasePlayer *pPlayer, CMoveData *pMove ) = 0;
	virtual void	StartTrackPredictionErrors( CBasePlayer *pPlayer ) = 0;
	virtual void	FinishTrackPredictionErrors( CBasePlayer *pPlayer ) = 0;
	virtual void	DiffPrint( char const *fmt, ... ) = 0;
	virtual Vector	GetPlayerMins( bool ducked ) const = 0;
	virtual Vector	GetPlayerMaxs( bool ducked ) const = 0;
	virtual Vector  GetPlayerViewOffset( bool ducked ) const = 0;
};

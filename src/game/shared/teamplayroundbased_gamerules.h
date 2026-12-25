#pragma once

#include "teamplay_gamerules.h"
#include "GameEventListener.h"

#define CTeamplayRoundBasedRules C_TeamplayRoundBasedRules
#define CTeamplayRoundBasedRulesProxy C_TeamplayRoundBasedRulesProxy

class CTeamplayRoundBasedRules;
class CTeamRoundTimer;

enum gamerules_roundstate_t
{

	GR_STATE_INIT = 0,

	GR_STATE_PREGAME,

	GR_STATE_STARTGAME,

	GR_STATE_PREROUND,

	GR_STATE_RND_RUNNING,

	GR_STATE_TEAM_WIN,

	GR_STATE_RESTART,

	GR_STATE_STALEMATE,

	GR_STATE_GAME_OVER,

	GR_STATE_BONUS,

	GR_STATE_BETWEEN_RNDS,

	GR_NUM_ROUND_STATES
};

enum {
	WINREASON_NONE =0,
	WINREASON_ALL_POINTS_CAPTURED,
	WINREASON_OPPONENTS_DEAD,
	WINREASON_FLAG_CAPTURE_LIMIT,
	WINREASON_DEFEND_UNTIL_TIME_LIMIT,
	WINREASON_STALEMATE,
	WINREASON_TIMELIMIT,
	WINREASON_WINLIMIT,
	WINREASON_WINDIFFLIMIT,
#if defined(TF_CLIENT_DLL) || defined(TF_DLL)
	WINREASON_RD_REACTOR_CAPTURED,
	WINREASON_RD_CORES_COLLECTED,
	WINREASON_RD_REACTOR_RETURNED,
	WINREASON_PD_POINTS,
	WINREASON_SCORED,
	WINREASON_STOPWATCH_WATCHING_ROUNDS,
	WINREASON_STOPWATCH_WATCHING_FINAL_ROUND,
	WINREASON_STOPWATCH_PLAYING_ROUNDS,
#endif
};

enum stalemate_reasons_t
{
	STALEMATE_JOIN_MID,
	STALEMATE_TIMER,
	STALEMATE_SERVER_TIMELIMIT,

	NUM_STALEMATE_REASONS,
};

class CGameRulesRoundStateInfo
{
public:
	gamerules_roundstate_t	m_iRoundState;
	const char				*m_pStateName;

	void (CTeamplayRoundBasedRules::*pfnEnterState)();
	void (CTeamplayRoundBasedRules::*pfnLeaveState)();
	void (CTeamplayRoundBasedRules::*pfnThink)();
};

class CTeamplayRoundBasedRulesProxy : public CGameRulesProxy
{
public:
	DECLARE_CLASS( CTeamplayRoundBasedRulesProxy, CGameRulesProxy );
	DECLARE_NETWORKCLASS();

	void OnPreDataChanged( DataUpdateType_t updateType );
	void OnDataChanged( DataUpdateType_t updateType );
};

class CTeamplayRoundBasedRules : public CTeamplayRules, public CGameEventListener
{
	DECLARE_CLASS( CTeamplayRoundBasedRules, CTeamplayRules );
public:
	CTeamplayRoundBasedRules();

	DECLARE_CLIENTCLASS_NOBASE();

	float GetLastRoundStateChangeTime( void ) const { return m_flLastRoundStateChangeTime; }
	float m_flLastRoundStateChangeTime;

	inline gamerules_roundstate_t State_Get( void ) { return m_iRoundState; }
	bool IsInWaitingForPlayers( void ) { return m_bInWaitingForPlayers; }
	virtual bool InRoundRestart( void );
	bool InStalemate( void ) { return State_Get() == GR_STATE_STALEMATE; }
	bool RoundHasBeenWon( void ) { return State_Get() == GR_STATE_TEAM_WIN; }
	virtual float GetNextRespawnWave( int iTeam, CBasePlayer *pPlayer );
	virtual bool HasPassedMinRespawnTime( CBasePlayer *pPlayer );
	virtual void LevelInitPostEntity( void );
	virtual float GetRespawnTimeScalar( int iTeam );
	virtual float GetRespawnWaveMaxLength( int iTeam, bool bScaleWithNumPlayers = true );
	virtual bool ShouldRespawnQuickly( CBasePlayer *pPlayer );
	virtual bool PointsMayBeCaptured( void );
	virtual void SetLastCapPointChanged( int iIndex );
	int GetLastCapPointChanged( void ) { return m_iLastCapPointChanged; }
	virtual int GetWinningTeam( void );
	int GetWinReason() { return m_iWinReason; }
	bool InOvertime( void ) { return m_bInOvertime; }
	bool InSetup( void ) { return m_bInSetup; }
	bool SwitchedTeamsThisRound( void ) { return m_bSwitchedTeamsThisRound; }
	virtual bool ShouldBalanceTeams( void );
	bool IsWaitingForTeams( void ) { return m_bAwaitingReadyRestart; }
	bool IsInStopWatch( void ) { return m_bStopWatch; }
	virtual void StopWatchModeThink( void );
	bool IsTeamReady( int iTeamNumber )
	{
		if ( iTeamNumber < 0 || iTeamNumber >= MAX_TEAMS_ARRAY_SAFE )
			return false;
		return m_bTeamReady[iTeamNumber];
	}
	bool IsPlayerReady( int iIndex )
	{
		if ( !IsIndexIntoPlayerArrayValid( iIndex ) )
			return false;
		return m_bPlayerReady[iIndex];
	}
	float GetNextRespawnWave( int iTeamNumber )
	{
		if ( iTeamNumber < 0 || iTeamNumber >= MAX_TEAMS_ARRAY_SAFE )
			return 0.0f;
		return m_flNextRespawnWave[iTeamNumber];
	}
	virtual void HandleTeamScoreModify( int iTeam, int iScore );
	float GetRoundRestartTime( void ) const { return m_flRestartRoundTime; }
	virtual bool IsInArenaMode( void ) const;
	virtual bool IsInKothMode( void ) const;
	virtual bool IsInTraining( void );
	virtual bool IsInItemTestingMode( void );
	bool HasMultipleTrains( void ) { return m_bMultipleTrains; }
	virtual int GetBonusRoundTime( bool bGameOver = false );
	virtual int GetPostMatchPeriod( void );
	int GetRoundsPlayed( void ) { return m_nRoundsPlayed; }
	float GetStateTransitionTime( void ) { return m_flStateTransitionTime; }
	virtual void Update( float frametime ) OVERRIDE;

	virtual void FireGameEvent( IGameEvent * event );

	virtual void OnPreDataChanged( DataUpdateType_t updateType );
	virtual void OnDataChanged( DataUpdateType_t updateType );
	virtual void HandleOvertimeBegin();
	virtual void GetTeamGlowColor( int nTeam, float &r, float &g, float &b );

private:
	bool m_bOldInWaitingForPlayers;
	bool m_bOldInOvertime;
	bool m_bOldInSetup;

public:
	virtual bool HaveCheatsBeenEnabledDuringLevel( void );
	float GetPreroundCountdownTime( void ) { return m_flCountdownTime; }

protected:
	CNetworkVar( gamerules_roundstate_t, m_iRoundState );
	CNetworkVar( bool, m_bInOvertime ); 
	CNetworkVar( bool, m_bInSetup ); 
	CNetworkVar( bool, m_bSwitchedTeamsThisRound );

protected:
	CNetworkVar( int,			m_iWinningTeam );				
	CNetworkVar( int,			m_iWinReason );
	CNetworkVar( bool,			m_bInWaitingForPlayers );
	CNetworkVar( bool,			m_bAwaitingReadyRestart );
	CNetworkVar( float,			m_flRestartRoundTime );
	CNetworkVar( float,			m_flMapResetTime );						
	CNetworkArray( float,		m_flNextRespawnWave, MAX_TEAMS_ARRAY_SAFE );		
	CNetworkArray( bool,		m_bTeamReady, MAX_TEAMS_ARRAY_SAFE );
	CNetworkVar( bool,			m_bStopWatch );
	CNetworkVar( bool,			m_bMultipleTrains ); 
	CNetworkArray( bool,		m_bPlayerReady, MAX_PLAYERS_ARRAY_SAFE );
	CNetworkVar( bool,			m_bCheatsEnabledDuringLevel );
	CNetworkVar( int, 			m_nRoundsPlayed );
	CNetworkVar( float,			m_flCountdownTime );
	CNetworkVar( float,			m_flStateTransitionTime );	
public:
	CNetworkArray( float,		m_TeamRespawnWaveTimes, MAX_TEAMS_ARRAY_SAFE );	

private:
	float m_flStartBalancingTeamsAt;
	float m_flNextBalanceTeamsTime;
	bool m_bPrintedUnbalanceWarning;
	float m_flFoundUnbalancedTeamsTime;

	float	m_flAutoBalanceQueueTimeEnd;
	int		m_nAutoBalanceQueuePlayerIndex;
	int		m_nAutoBalanceQueuePlayerScore;

	int		m_nLastEventFiredTime;
protected:
	bool	m_bAllowBetweenRounds;

public:

	float	m_flStopWatchTotalTime;
	int		m_iLastCapPointChanged;
};

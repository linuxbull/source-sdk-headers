#pragma once

#include "c_baseentity.h"
#include "string_t.h"
#include "igamesystem.h"

#define CGameRules C_GameRules
#define CGameRulesProxy C_GameRulesProxy

#define CBaseCombatWeapon C_BaseCombatWeapon

class CBaseCombatWeapon;
class CBaseCombatCharacter;
class CBasePlayer;
class KeyValues;
class ConVarRef;
struct edict_t;

enum
{
	AUTOAIM_NONE = 0,		
	AUTOAIM_ON,				
	AUTOAIM_ON_CONSOLE,		
};

enum
{	
	GR_NONE = 0,

	GR_WEAPON_RESPAWN_YES,
	GR_WEAPON_RESPAWN_NO,

	GR_AMMO_RESPAWN_YES,
	GR_AMMO_RESPAWN_NO,

	GR_ITEM_RESPAWN_YES,
	GR_ITEM_RESPAWN_NO,

	GR_PLR_DROP_GUN_ALL,
	GR_PLR_DROP_GUN_ACTIVE,
	GR_PLR_DROP_GUN_NO,

	GR_PLR_DROP_AMMO_ALL,
	GR_PLR_DROP_AMMO_ACTIVE,
	GR_PLR_DROP_AMMO_NO,
};

enum
{
	GR_NOTTEAMMATE = 0,
	GR_TEAMMATE,
	GR_ENEMY,
	GR_ALLY,
	GR_NEUTRAL,
};

class CGameRulesProxy : public CBaseEntity
{
public:
	DECLARE_CLASS( CGameRulesProxy, CBaseEntity );
	DECLARE_NETWORKCLASS();
	CGameRulesProxy();
	~CGameRulesProxy();

	virtual int ObjectCaps( void );
	virtual int UpdateTransmitState( void );
};

abstract_class CGameRules : public CAutoGameSystemPerFrame
{
public:
	DECLARE_CLASS_GAMEROOT( CGameRules, CAutoGameSystemPerFrame );

	virtual char const *Name();
	CGameRules( void );
	virtual ~CGameRules( void );
	virtual void LevelShutdownPostEntity() OVERRIDE;

	virtual bool Damage_IsTimeBased( int iDmgType ) = 0;
	virtual bool Damage_ShouldGibCorpse( int iDmgType ) = 0;
	virtual bool Damage_ShowOnHUD( int iDmgType ) = 0;
	virtual bool Damage_NoPhysicsForce( int iDmgType ) = 0;
	virtual bool Damage_ShouldNotBleed( int iDmgType ) = 0;
	virtual int Damage_GetTimeBased( void ) = 0;
	virtual int Damage_GetShouldGibCorpse( void ) = 0;
	virtual int Damage_GetShowOnHud( void ) = 0;
	virtual int Damage_GetNoPhysicsForce( void ) = 0;
	virtual int Damage_GetShouldNotBleed( void ) = 0;

	virtual bool SwitchToNextBestWeapon( CBaseCombatCharacter *pPlayer, CBaseCombatWeapon *pCurrentWeapon );
	virtual CBaseCombatWeapon *GetNextBestWeapon( CBaseCombatCharacter *pPlayer, CBaseCombatWeapon *pCurrentWeapon );
	virtual bool ShouldCollide( int collisionGroup0, int collisionGroup1 );
	virtual int DefaultFOV( void );

	inline void NetworkStateChanged() {}
	inline void NetworkStateChanged( void *pVar ) {}

	virtual const CViewVectors* GetViewVectors() const;
	virtual float GetAmmoDamage( CBaseEntity *pAttacker, CBaseEntity *pVictim, int nAmmoType );
	virtual float GetDamageMultiplier( void );
	virtual bool IsMultiplayer( void ) = 0;
	virtual const unsigned char *GetEncryptionKey();
	virtual bool InRoundRestart( void );
	virtual bool AllowThirdPersonCamera( void );
	virtual void ClientCommandKeyValues( edict_t *pEntity, KeyValues *pKeyValues );
	virtual bool IsConnectedUserInfoChangeAllowed( CBasePlayer *pPlayer );

	virtual bool IsBonusChallengeTimeBased( void );
	virtual bool AllowMapParticleEffect( const char *pszParticleEffect );
	virtual bool AllowWeatherParticles( void );
	virtual bool AllowMapVisionFilterShaders( void );
	virtual const char* TranslateEffectForVisionFilter( const char *pchEffectType, const char *pchEffectName );
	virtual bool IsLocalPlayer( int nEntIndex );
	virtual void ModifySentChat( char *pBuf, int iBufSize );
	virtual bool ShouldConfirmOnDisconnect();

	virtual const char *GetGameTypeName( void );
	virtual int GetGameType( void );
	virtual bool ShouldDrawHeadLabels();
	virtual void ClientSpawned( edict_t * pPlayer );
	virtual void OnFileReceived( const char * fileName, unsigned int transferID );
	virtual bool IsHolidayActive( int eHoliday ) const;
	virtual bool IsManualMapChangeOkay( const char **pszReason );
	virtual void RegisterScriptFunctions();
	virtual void SaveConvar( const ConVarRef & cvar );
	virtual void RevertSavedConvars();
	virtual bool HasSavedConvar( const string_t cvarName );

protected:
	CUtlVector< string_t > m_SavedConvars;
};

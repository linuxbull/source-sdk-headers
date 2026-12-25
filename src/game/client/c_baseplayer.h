#pragma once
#include "c_playerlocaldata.h"
#include "c_basecombatcharacter.h"
#include "PlayerState.h"
#include "usercmd.h"
#include "shareddefs.h"
#include "baseplayer_shared.h"
#include "timedevent.h"
#include "tier1/smartptr.h"
#include "SoundEmitterSystem/isoundemittersystembase.h"
#include "GameEventListener.h"
#if defined USES_ECON_ITEMS
#include "econ_item_view.h"
#endif

class C_BaseViewModel;
class CFlashlightEffect;
class C_EconWearable;
class CHintSystem;
class WaterDebrisEffect;
class CSteamID;
class CViewSetup;
struct surfacedata_t;

class C_CommandContext
{
public:
	bool			needsprocessing;
	CUserCmd		cmd;
	int				command_number;
};

class C_PredictionError
{
public:
	float	time;
	Vector	error;
};

class C_BasePlayer : public C_BaseCombatCharacter, public CGameEventListener
{

public:
	DECLARE_CLASS( C_BasePlayer, C_BaseCombatCharacter );
	DECLARE_CLIENTCLASS();
	DECLARE_PREDICTABLE();
	DECLARE_INTERPOLATION();
	C_BasePlayer();
	virtual			~C_BasePlayer();
	virtual void	Spawn( void );
	virtual void	SharedSpawn();
	virtual bool	GetSteamID( CSteamID *pID );
	virtual void	OnPreDataChanged( DataUpdateType_t updateType );
	virtual void	OnDataChanged( DataUpdateType_t updateType );
	virtual void	PreDataUpdate( DataUpdateType_t updateType );
	virtual void	PostDataUpdate( DataUpdateType_t updateType );
	virtual void	ReceiveMessage( int classID, bf_read &msg );
	virtual void	OnRestore();
	virtual void	AddEntity( void );
	virtual void	MakeTracer( const Vector &vecTracerSrc, const trace_t &tr, int iTracerType );
	virtual void	GetToolRecordingState( KeyValues *msg );
	virtual float GetPlayerMaxSpeed();
	virtual C_BaseCombatWeapon	*GetActiveWeapon( void ) const;
	virtual const char			*GetTracerType( void );
	virtual void		CalcView( Vector &eyeOrigin, QAngle &eyeAngles, float &zNear, float &zFar, float &fov );
	virtual void		CalcViewModelView( const Vector& eyeOrigin, const QAngle& eyeAngles);
	virtual float		CalcRoll (const QAngle& angles, const Vector& velocity, float rollangle, float rollspeed);
	virtual void			SetPlayerUnderwater( bool state );
	bool					IsPlayerUnderwater( void ) { return m_bPlayerUnderwater; }
	virtual Vector			Weapon_ShootPosition();
	virtual void			Weapon_DropPrimary( void );
	virtual Vector			GetAutoaimVector( float flScale );
	virtual bool	CreateMove( float flInputSampleTime, CUserCmd *pCmd );
	virtual void	AvoidPhysicsProps( CUserCmd *pCmd );
	virtual void	PlayerUse( void );
	virtual bool	IsUseableEntity( CBaseEntity *pEntity, unsigned int requiredCaps );
	virtual bool	IsPlayer( void ) const;
	virtual int		GetHealth() const;
	int		GetBonusProgress() const { return m_iBonusProgress; }
	int		GetBonusChallenge() const { return m_iBonusChallenge; }
	virtual int			GetObserverMode() const;
	virtual CBaseEntity	*GetObserverTarget() const;
	bool IsBot( void ) const { return false; }
	virtual Vector		 EyePosition();
	virtual const QAngle &EyeAngles();
	virtual const QAngle &LocalEyeAngles();
	virtual IRagdoll* GetRepresentativeRagdoll() const;
	virtual bool GetRagdollInitBoneArrays( matrix3x4_t *pDeltaBones0, matrix3x4_t *pDeltaBones1, matrix3x4_t *pCurrentBones, float boneDt ) OVERRIDE;
	virtual void	TeamChange( int iNewTeam );
	virtual bool				IsAllowedToSwitchWeapons( void );
	virtual C_BaseCombatWeapon	*GetActiveWeaponForSelection( void );
	virtual C_BaseAnimating*	GetRenderedWeaponModel();
	virtual bool				IsOverridingViewmodel( void );
	virtual int					DrawOverriddenViewmodel( C_BaseViewModel *pViewmodel, int flags );
	virtual float				GetDefaultAnimSpeed( void );
	void						SetMaxSpeed( float flMaxSpeed ) { m_flMaxspeed = flMaxSpeed; }
	float						MaxSpeed() const		{ return m_flMaxspeed; }
	virtual ShadowType_t		ShadowCastType();
	virtual bool				ShouldReceiveProjectedTextures( int flags );
	virtual void				ThirdPersonSwitch( bool bThirdperson );
	virtual bool				CanSetSoundMixer( void );
	virtual int					GetVisionFilterFlags( bool bWeaponsCheck = false );
	virtual void				CalculateVisionUsingCurrentFlags( void );
	virtual bool				ViewModel_IsTransparent( void );
	virtual bool				ViewModel_IsUsingFBTexture( void );
	virtual void				PhysicsSimulate( void );
	virtual unsigned int	PhysicsSolidMaskForEntity( void ) const;
	virtual bool				ShouldPredict( void );
	virtual void				PreThink( void );
	virtual void				PostThink( void );
	virtual void				ItemPreFrame( void );
	virtual void				ItemPostFrame( void );
	virtual void				AbortReload( void );
	virtual void				SelectLastItem(void);
	virtual void				Weapon_SetLast( C_BaseCombatWeapon *pWeapon );
	virtual bool				Weapon_ShouldSetLast( C_BaseCombatWeapon *pOldWeapon, C_BaseCombatWeapon *pNewWeapon );
	virtual bool				Weapon_ShouldSelectItem( C_BaseCombatWeapon *pWeapon );
	virtual	bool				Weapon_Switch( C_BaseCombatWeapon *pWeapon, int viewmodelindex = 0 );
	virtual C_BaseCombatWeapon *GetLastWeapon( void );
	virtual void 				SelectItem( const char *pstr, int iSubType = 0 );
	virtual void				UpdateClientData( void );
	virtual float				GetFOV( void );
	virtual bool				IsZoomed( void );
	virtual void				ViewPunch( const QAngle &angleOffset );
	virtual void				Simulate();
	virtual bool				ShouldInterpolate();
	virtual bool				ShouldDraw();
	virtual int					DrawModel( int flags );
	virtual void				OverrideView( CViewSetup *pSetup );
	virtual const Vector		GetPlayerMins( void ) const;
	virtual const Vector		GetPlayerMaxs( void ) const;
	virtual void	SetVehicleRole( int nRole );
	virtual void			SetAnimation( PLAYER_ANIM playerAnim );
	float					GetDeathTime( void ) { return m_flDeathTime; }
	virtual float GetMinFOV() const;
	virtual void DoMuzzleFlash();
	virtual void PlayPlayerJingle();
	virtual void UpdateStepSound( surfacedata_t *psurface, const Vector &vecOrigin, const Vector &vecVelocity  );
	virtual void PlayStepSound( Vector &vecOrigin, surfacedata_t *psurface, float fvol, bool force );
	virtual surfacedata_t * GetFootstepSurface( const Vector &origin, const char *surfaceName );
	virtual void GetStepSoundVelocities( float *velwalk, float *velrun );
	virtual void SetStepSoundTime( stepsoundtimes_t iStepSoundTime, bool bWalking );
	virtual const char *GetOverrideStepSound( const char *pszBaseStepSoundName );
	virtual void OnEmitFootstepSound( const CSoundParameters& params, const Vector& vecOrigin, float fVolume );
	virtual void ExitLadder();
	surfacedata_t *GetSurfaceData( void ) { return m_pSurfaceData; }
	void SetLadderNormal( Vector vecLadderNormal ) { m_vecLadderNormal = vecLadderNormal; }
	virtual CHintSystem		*Hints( void );
	virtual	IMaterial *GetHeadLabelMaterial( void );
	fogparams_t				*GetFogParams( void ) { return &m_CurrentFog; }
	float					GetFOVTime( void ){ return m_flFOVTime; }
	virtual void			OnAchievementAchieved( int iAchievement );
	void					SetNextAchievementAnnounceTime( float flTime ){ m_flNextAchievementAnnounceTime = flTime; }
#if defined USES_ECON_ITEMS
	virtual void			UpdateWearables();
#endif
	bool					HasFiredWeapon( void ) { return m_bFiredWeapon; }
	void					SetFiredWeapon( bool bFlag ) { m_bFiredWeapon = bFlag; }
	virtual bool			CanUseFirstPersonCommand( void );

protected:
	fogparams_t				m_CurrentFog;
	EHANDLE					m_hOldFogController;

public:
	int m_StuckLast;
	CNetworkVarEmbedded( CPlayerLocalData, m_Local );
#if defined USES_ECON_ITEMS
	CNetworkVarEmbedded( CAttributeList, m_AttributeList );
#endif
	CPlayerState			pl;
	int						m_iFOV;
	int						m_iFOVStart;
	float					m_flFOVTime;
	int						m_iDefaultFOV;
	EHANDLE					m_hZoomOwner;
	bool			m_fOnTarget;
	char			m_szAnimExtension[32];
	int				m_afButtonLast;
	int				m_afButtonPressed;
	int				m_afButtonReleased;
	int				m_nButtons;
	CUserCmd		*m_pCurrentCommand;
	EHANDLE			m_hConstraintEntity;
	Vector			m_vecConstraintCenter;
	float			m_flConstraintRadius;
	float			m_flConstraintWidth;
	float			m_flConstraintSpeedFactor;

protected:
	virtual void		CalcObserverView( Vector& eyeOrigin, QAngle& eyeAngles, float& fov );
	virtual Vector		GetChaseCamViewOffset( CBaseEntity *target );
	virtual void		CalcInEyeCamView( Vector& eyeOrigin, QAngle& eyeAngles, float& fov );
	virtual float		GetDeathCamInterpolationTime();
	virtual void		CalcDeathCamView( Vector& eyeOrigin, QAngle& eyeAngles, float& fov );
	virtual void		CalcFreezeCamView( Vector& eyeOrigin, QAngle& eyeAngles, float& fov );
	virtual void SetLocalViewAngles( const QAngle &viewAngles );
	virtual void SetViewAngles( const QAngle& ang );
	virtual void	FireGameEvent( IGameEvent *event );

protected:
	int				m_iObserverMode;
	EHANDLE			m_hObserverTarget;
	float			m_flObserverChaseDistance;
	Vector			m_vecFreezeFrameStart;
	float			m_flFreezeFrameStartTime;
	float			m_flFreezeFrameDistance;
	bool			m_bWasFreezeFraming;
	float			m_flDeathTime;
	float			m_flStepSoundTime;
	bool			m_IsFootprintOnLeft;

private:
	C_BasePlayer( const C_BasePlayer & );
	EHANDLE			m_hVehicle;
	EHANDLE			m_hOldVehicle;
	EHANDLE			m_hUseEntity;
	float			m_flMaxspeed;
	int				m_iBonusProgress;
	int				m_iBonusChallenge;
	CInterpolatedVar< Vector >	m_iv_vecViewOffset;
	Vector			m_vecWaterJumpVel;
	float			m_flWaterJumpTime;
	int				m_nImpulse;
	float			m_flSwimSoundTime;
	Vector			m_vecLadderNormal;
	QAngle			m_vecOldViewAngles;
	bool			m_bWasFrozen;
	int				m_flPhysics;
	int				m_nTickBase;
	int				m_nFinalPredictedTick;
	EHANDLE			m_pCurrentVguiScreen;
	bool			m_bFiredWeapon;
	CFlashlightEffect *m_pFlashlight;
	typedef CHandle<C_BaseCombatWeapon> CBaseCombatWeaponHandle;
	CNetworkVar( CBaseCombatWeaponHandle, m_hLastWeapon );
#if !defined( NO_ENTITY_PREDICTION )
	CUtlVector< CHandle< C_BaseEntity > > m_SimulatedByThisPlayer;
#endif
	CHandle< C_BaseViewModel >	m_hViewModel[ MAX_VIEWMODELS ];
	float					m_flOldPlayerZ;
	float					m_flOldPlayerViewOffsetZ;
	Vector	m_vecVehicleViewOrigin;
	QAngle	m_vecVehicleViewAngles;
	float	m_flVehicleViewFOV;
	int		m_nVehicleViewSavedFrame;
	int				m_iOldAmmo[ MAX_AMMO_TYPES ];
	C_CommandContext		m_CommandContext;
	float							m_flWaterSurfaceZ;
	bool							m_bResampleWaterSurface;
	TimedEvent						m_tWaterParticleTimer;
	CSmartPtr<WaterDebrisEffect>	m_pWaterEmitter;
	bool							m_bPlayerUnderwater;
	float m_flNextAvoidanceTime;
	float m_flAvoidanceRight;
	float m_flAvoidanceForward;
	float m_flAvoidanceDotForward;
	float m_flAvoidanceDotRight;

protected:
	virtual bool IsDucked( void ) const;
	virtual bool IsDucking( void ) const;
	virtual float GetFallVelocity( void );
	float m_flLaggedMovementValue;
	Vector m_vecPredictionError;
	float m_flPredictionErrorTime;
	Vector m_vecPreviouslyPredictedOrigin;
	char m_szLastPlaceName[MAX_PLACE_NAME_LENGTH];
	int				m_surfaceProps;
	surfacedata_t*	m_pSurfaceData;
	float			m_surfaceFriction;
	char			m_chTextureType;
	bool			m_bSentFreezeFrame;
	float			m_flFreezeZOffset;
	float			m_flNextAchievementAnnounceTime;
	int				m_nForceVisionFilterFlags;
	int				m_nLocalPlayerVisionFlags;
#if defined USES_ECON_ITEMS
	CUtlVector<CHandle<C_EconWearable > >	m_hMyWearables;
#endif

private:
	struct StepSoundCache_t
		{
		StepSoundCache_t() : m_usSoundNameIndex( 0 ) {}
		CSoundParameters	m_SoundParameters;
		unsigned short		m_usSoundNameIndex;
		};
	StepSoundCache_t		m_StepSoundCache[ 2 ];

public:
	const char *GetLastKnownPlaceName( void ) const	{ return m_szLastPlaceName; }
	float GetLaggedMovementValue( void ){ return m_flLaggedMovementValue;	}
	void SetOldPlayerZ( float flOld ) { m_flOldPlayerZ = flOld;	}
};

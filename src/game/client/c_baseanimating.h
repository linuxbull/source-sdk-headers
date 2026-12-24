#pragma once
#include "c_baseentity.h"
#include "studio.h"
#include "mouthinfo.h"
#include "animationlayer.h"
#include "sequence_Transitioner.h"
#include "bone_accessor.h"
#include "tier0/threadtools.h"
#include "datacache/idatacache.h"
#include "engine/ivmodelinfo.h"
#include "engine/ivmodelrender.h"
#include "tier1/utllinkedlist.h"

class IRagdoll;
class CRagdoll;
class CIKContext;
class C_RopeKeyframe;
class CBoneBitList;
class CBoneMergeCache;
class KeyValues;
class CJiggleBones;
class IBoneSetup;
class IMaterial;
class CAttachmentData;
struct ClientModelRenderInfo_t;
struct RagdollInfo_t;
struct SpatializationInfo_t;
struct Ray_t;

typedef unsigned int			ClientSideAnimationListHandle_t;

#define CBaseAnimating C_BaseAnimating

class C_BaseAnimating : public C_BaseEntity, private IModelLoadCallback
{

public:
	DECLARE_CLASS( C_BaseAnimating, C_BaseEntity );
	DECLARE_CLIENTCLASS();
	DECLARE_PREDICTABLE();
	DECLARE_INTERPOLATION();
	enum
		{
		NUM_POSEPAREMETERS = 24,
		NUM_BONECTRLS = 4
		};
	C_BaseAnimating();
	virtual C_BaseAnimating*		GetBaseAnimating();
	virtual bool UsesPowerOfTwoFrameBufferTexture( void );
	virtual bool	Interpolate( float currentTime );
	virtual void	Simulate();
	virtual void	Release();
	virtual unsigned char	GetClientSideFade( void );
	virtual void	GetBoneControllers(float controllers[MAXSTUDIOBONECTRLS]);
	virtual float	SetBoneController ( int iController, float flValue );
	virtual void	GetAimEntOrigin( IClientEntity *pAttachedTo, Vector *pAbsOrigin, QAngle *pAbsAngles );
	virtual void GetPoseParameters( CStudioHdr *pStudioHdr, float poseParameter[MAXSTUDIOPOSEPARAM] );
	virtual void BuildTransformations( CStudioHdr *pStudioHdr, Vector *pos, Quaternion q[], const matrix3x4_t& cameraTransform, int boneMask, CBoneBitList &boneComputed );
	virtual void ApplyBoneMatrixTransform( matrix3x4_t& transform );
	virtual int	VPhysicsGetObjectList( IPhysicsObject **pList, int listMax );
	virtual bool SetupBones( matrix3x4_t *pBoneToWorldOut, int nMaxBones, int boneMask, float currentTime );
	virtual void UpdateIKLocks( float currentTime );
	virtual void CalculateIKLocks( float currentTime );
	virtual bool ShouldDraw();
	virtual void UpdateVisibility() OVERRIDE;
	virtual int DrawModel( int flags );
	virtual int	InternalDrawModel( int flags );
	virtual bool OnInternalDrawModel( ClientModelRenderInfo_t *pInfo );
	virtual bool OnPostInternalDrawModel( ClientModelRenderInfo_t *pInfo );
	virtual IMaterial* GetEconWeaponMaterialOverride( int iTeam );
	virtual CMouthInfo *GetMouth();
	virtual void	ControlMouth( CStudioHdr *pStudioHdr );
	virtual void DoAnimationEvents( CStudioHdr *pStudio );
	virtual void FireEvent( const Vector& origin, const QAngle& angles, int event, const char *options );
	virtual void FireObsoleteEvent( const Vector& origin, const QAngle& angles, int event, const char *options );
	virtual const char* ModifyEventParticles( const char* token );
	virtual bool DispatchMuzzleEffect( const char *options, bool isFirstPerson );
	virtual void ValidateModelIndex( void );
	virtual CStudioHdr *OnNewModel( void );
	virtual void SetPredictable( bool state );
	virtual	void StandardBlendingRules( CStudioHdr *pStudioHdr, Vector pos[], Quaternion q[], float currentTime, int boneMask );
	virtual void AccumulateLayers( IBoneSetup &boneSetup, Vector pos[], Quaternion q[], float currentTime );
	virtual void ChildLayerBlend( Vector pos[], Quaternion q[], float currentTime, int boneMask );
	virtual int		LookupAttachment( const char *pAttachmentName );
	virtual void		AttachEntityToBone( C_BaseAnimating* attachTarget, int boneIndexAttached=-1, Vector bonePosition=Vector(0,0,0), QAngle boneAngles=QAngle(0,0,0) );
	virtual void		NotifyBoneAttached( C_BaseAnimating* attachTarget );
	virtual void		UpdateBoneAttachments( void );
	virtual void					PreDataUpdate( DataUpdateType_t updateType );
	virtual void					PostDataUpdate( DataUpdateType_t updateType );
	virtual int						RestoreData( const char *context, int slot, int type );
	virtual void					NotifyShouldTransmit( ShouldTransmitState_t state );
	virtual void					OnPreDataChanged( DataUpdateType_t updateType );
	virtual void					OnDataChanged( DataUpdateType_t updateType );
	virtual void					AddEntity( void );
	virtual bool					IsSelfAnimating();
	virtual void					ResetLatched();
	virtual void					GetRenderBounds( Vector& theMins, Vector& theMaxs );
	virtual const Vector&			GetRenderOrigin( void );
	virtual const QAngle&			GetRenderAngles( void );
	virtual bool					GetSoundSpatialization( SpatializationInfo_t& info );
	virtual bool					GetAttachment( int number, Vector &origin );
	virtual bool					GetAttachment( int number, Vector &origin, QAngle &angles );
	virtual bool					GetAttachment( int number, matrix3x4_t &matrix );
	virtual bool					GetAttachmentVelocity( int number, Vector &originVel, Quaternion &angleVel );
	virtual ShadowType_t			ShadowCastType();
	virtual CollideType_t			GetCollideType( void );
	virtual bool					TestCollision( const Ray_t &ray, unsigned int fContentsMask, trace_t& tr );
	virtual bool					TestHitboxes( const Ray_t &ray, unsigned int fContentsMask, trace_t& tr );
	virtual C_BaseAnimating			*BecomeRagdollOnClient();
	virtual void					SaveRagdollInfo( int numbones, const matrix3x4_t &cameraTransform, CBoneAccessor &pBoneToWorld );
	virtual bool					RetrieveRagdollInfo( Vector *pos, Quaternion *q );
	virtual void					Clear( void );
	virtual bool					GetRagdollInitBoneArrays( matrix3x4_t *pDeltaBones0, matrix3x4_t *pDeltaBones1, matrix3x4_t *pCurrentBones, float boneDt );
	virtual int GetBody();
	virtual int GetSkin();
	float							GetModelScale() const { return m_flModelScale; }
	virtual	void					RefreshCollisionBounds( void );
	virtual void					SetSequence(int nSequence);
	virtual void					StudioFrameAdvance();
	virtual float					FrameAdvance( float flInterval = 0.0f );
	virtual float					GetSequenceCycleRate( CStudioHdr *pStudioHdr, int iSequence );
	virtual void					UpdateClientSideAnimation();
	virtual unsigned int			ComputeClientSideAnimationFlags();
	virtual void ResetClientsideFrame( void );
	virtual bool					IsActivityFinished( void );
	inline bool						SequenceLoops( void ) { return m_bSequenceLoops; }
	virtual void					UncorrectViewModelAttachment( Vector &vOrigin );
	struct AutoAllowBoneAccess
		{
		AutoAllowBoneAccess( bool bAllowForNormalModels, bool bAllowForViewModels );
		~AutoAllowBoneAccess( void );
		};
	virtual void					VPhysicsUpdate( IPhysicsObject *pPhysics );
	virtual void DoMuzzleFlash();
	virtual void ProcessMuzzleFlashEvent();
	virtual void SetServerIntendedCycle( float intended );
	virtual float GetServerIntendedCycle( void );
	virtual void					GetToolRecordingState( KeyValues *msg );
	virtual void					CleanupToolRecordingState( KeyValues *msg );
	virtual bool					ShouldResetSequenceOnNewModel( void );
	virtual bool					IsViewModel() const;
	virtual void					UpdateOnRemove( void );

protected:
	virtual void					FormatViewModelAttachment( int nAttachment, matrix3x4_t &attachmentToWorld );
	virtual bool					IsMenuModel() const;
	virtual int						GetStudioBody( void );
	virtual bool					CalcAttachments();
	virtual bool					ShouldFlipViewModel();

private:
	virtual float					LastBoneChangedTime();

public:
	CRagdoll						*m_pRagdoll;
	int								m_nSkin;
	int								m_nBody;
	int								m_nHitboxSet;
	CSequenceTransitioner			m_SequenceTransitioner;

protected:
	CIKContext						*m_pIk;
	int								m_iEyeAttachment;
	float							m_flPlaybackRate;
	bool							m_bStoreRagdollInfo;
	RagdollInfo_t					*m_pRagdollInfo;
	Vector							m_vecForce;
	int								m_nForceBone;
	unsigned long					m_iMostRecentModelBoneCounter;
	unsigned long					m_iMostRecentBoneSetupRequest;
	int								m_iPrevBoneMask;
	int								m_iAccumulatedBoneMask;
	CBoneAccessor					m_BoneAccessor;
	CThreadFastMutex				m_BoneSetupLock;
	ClientSideAnimationListHandle_t	m_ClientSideAnimationListHandle;
	bool							m_bClientSideFrameReset;
	CUtlVector<CHandle<C_BaseAnimating> > m_BoneAttachments;
	int								m_boneIndexAttached;
	Vector							m_bonePosition;
	QAngle							m_boneAngles;
	CHandle<C_BaseAnimating>		m_pAttachedTo;

protected:
	float							m_fadeMinDist;
	float							m_fadeMaxDist;
	float							m_flFadeScale;

private:
	float							m_flGroundSpeed;
	float							m_flLastEventCheck;
	bool							m_bSequenceFinished;
	bool							m_bSequenceLoops;
	CMouthInfo						m_mouth;
	CNetworkVar( float, m_flModelScale );
	float							m_flPoseParameter[MAXSTUDIOPOSEPARAM];
	CInterpolatedVarArray< float, MAXSTUDIOPOSEPARAM >		m_iv_flPoseParameter;
	float							m_flOldPoseParameters[MAXSTUDIOPOSEPARAM];
	int								m_nPrevSequence;
	int								m_nRestoreSequence;
	CUtlLinkedList<C_RopeKeyframe*,unsigned short> m_Ropes;
	float							m_flPrevEventCycle;
	int								m_nEventSequence;
	float							m_flEncodedController[MAXSTUDIOBONECTRLS];
	CInterpolatedVarArray< float, MAXSTUDIOBONECTRLS >		m_iv_flEncodedController;
	float							m_flOldEncodedController[MAXSTUDIOBONECTRLS];
	bool							m_bClientSideAnimation;
	bool							m_bLastClientSideFrameReset;
	int								m_nNewSequenceParity;
	int								m_nResetEventsParity;
	int								m_nPrevNewSequenceParity;
	int								m_nPrevResetEventsParity;
	bool							m_builtRagdoll;
	Vector							m_vecPreRagdollMins;
	Vector							m_vecPreRagdollMaxs;
	int								m_nSequence;
	bool							m_bReceivedSequence;

protected:
	float							m_flCycle;
	CInterpolatedVar< float >		m_iv_flCycle;
	float							m_flOldCycle;
	bool							m_bNoModelParticles;

private:
	float							m_flOldModelScale;
	int								m_nOldSequence;
	CBoneMergeCache					*m_pBoneMergeCache;
	CUtlVector< matrix3x4_t >		m_CachedBoneData;
	memhandle_t						m_hitboxBoneCacheHandle;
	float							m_flLastBoneSetupTime;
	CJiggleBones					*m_pJiggleBones;
	CUtlVector<CAttachmentData>		m_Attachments;
	EHANDLE							m_hLightingOrigin;
	EHANDLE							m_hLightingOriginRelative;
	CNetworkVar( unsigned char, m_nMuzzleFlashParity );
	unsigned char m_nOldMuzzleFlashParity;
	bool							m_bInitModelEffects;
	bool							m_bDelayInitModelEffects;
	bool							m_bDynamicModelAllowed;
	bool							m_bDynamicModelPending;
	bool							m_bResetSequenceInfoOnLoad;
	CRefCountedModelIndex			m_AutoRefModelIndex;

public:
	void							EnableDynamicModels() { m_bDynamicModelAllowed = true; }
	bool							IsDynamicModelLoading() const { return m_bDynamicModelPending; }

private:
	virtual void					OnModelLoadComplete( const model_t* pModel );

private:
	mutable CStudioHdr				*m_pStudioHdr;
	mutable MDLHandle_t				m_hStudioHdr;
	CThreadFastMutex				m_StudioHdrInitLock;
	bool							m_bHasAttachedParticles;
};

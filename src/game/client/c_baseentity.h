#pragma once
#include "Color.h"
#include "client_class.h"
#include "datamap.h"
#include "engine/IClientLeafSystem.h"
#include "icliententity.h"
#include "mathlib/mathlib.h"
#include "mathlib/vector.h"
#include "string_t.h"
#include "tier0/basetypes.h"
#include "tier0/threadtools.h"
#include "tier1/utlvector.h"
#include "toolframework/itoolentity.h"
#if !defined(NO_ENTITY_PREDICTION)
#include "predictableid.h"
#endif
#include "collisionproperty.h"
#include "ehandle.h"
#include "interpolatedvar.h"
#include "networkvar.h"
#include "particle_property.h"
#include "predictable_entity.h"
#include "shareddefs.h"

class C_BaseEntity;
#ifndef CBaseEntity
#define CBaseEntity C_BaseEntity
#endif
class C_Team;
class IPhysicsObject;
class IClientVehicle;
class C_BasePlayer;
#ifndef CBasePlayer
#define CBasePlayer C_BasePlayer
#endif
class CStudioHdr;
class CDamageModifier;
class C_BaseAnimating;
class C_BaseCombatCharacter;
class CUserCmd;
class C_BaseCombatWeapon;
struct EmitSound_t;
struct StartSoundParams_t;
class CTakeDamageInfo;
class CEntityMapData;
class CDmgAccumulator;
class IHasAttributes;
class CNewParticleEffect;
class CMouthInfo;
class ITraceFilter;
struct FireBulletsInfo_t;
class ISave;
class IRestore;
class KeyValues;
class bf_read;

typedef unsigned int AimEntsListHandle_t;
#define INVALID_AIMENTS_LIST_HANDLE (AimEntsListHandle_t) ~0

#define ADDDECAL_TO_ALL_LODS -1

enum CollideType_t {
  ENTITY_SHOULD_NOT_COLLIDE = 0,
  ENTITY_SHOULD_COLLIDE,
  ENTITY_SHOULD_RESPOND
};

class VarMapEntry_t {
public:
  unsigned short type;
  unsigned short m_bNeedsToInterpolate;
  void *data;
  IInterpolatedVar *watcher;
};
struct VarMapping_t {
  VarMapping_t() { m_nInterpolatedEntries = 0; }
  CUtlVector<VarMapEntry_t> m_Entries;
  int m_nInterpolatedEntries;
  float m_lastInterpolationTime;
};

#define MULTIPLAYER_BACKUP 90

typedef CHandle<C_BaseEntity> EHANDLE;
typedef void (C_BaseEntity::*BASEPTR)(void);
typedef void (C_BaseEntity::*ENTITYFUNCPTR)(C_BaseEntity *pOther);

#include "groundlink.h"
#include "touchlink.h"

#if !defined(NO_ENTITY_PREDICTION)
struct PredictionContext {
  PredictionContext() {
    m_bActive = false;
    m_nCreationCommandNumber = -1;
    m_pszCreationModule = NULL;
    m_nCreationLineNumber = 0;
  }
  bool m_bActive;
  int m_nCreationCommandNumber;
  char const *m_pszCreationModule;
  int m_nCreationLineNumber;
  CHandle<C_BaseEntity> m_hServerEntity;
};
#endif

struct thinkfunc_t {
  BASEPTR m_pfnThink;
  string_t m_iszContext;
  int m_nNextThinkTick;
  int m_nLastThinkTick;
};

class C_BaseEntity : public IClientEntity {
  DECLARE_CLASS_NOBASE(C_BaseEntity);

public:
  DECLARE_DATADESC();
  DECLARE_CLIENTCLASS();
  DECLARE_PREDICTABLE();
  C_BaseEntity();
  virtual ~C_BaseEntity();
  virtual void FireBullets(const FireBulletsInfo_t &info);
  virtual void ModifyFireBulletsDamage(CTakeDamageInfo *dmgInfo);
  virtual bool ShouldDrawUnderwaterBulletBubbles();
  virtual bool ShouldDrawWaterImpacts(void);
  virtual bool HandleShotImpactingWater(const FireBulletsInfo_t &info,
                                        const Vector &vecEnd,
                                        ITraceFilter *pTraceFilter,
                                        Vector *pVecTracerDest);
  virtual ITraceFilter *GetBeamTraceFilter(void);
  virtual void DispatchTraceAttack(const CTakeDamageInfo &info,
                                   const Vector &vecDir, trace_t *ptr,
                                   CDmgAccumulator *pAccumulator = NULL);
  virtual void TraceAttack(const CTakeDamageInfo &info, const Vector &vecDir,
                           trace_t *ptr, CDmgAccumulator *pAccumulator = NULL);
  virtual void DoImpactEffect(trace_t &tr, int nDamageType);
  virtual void MakeTracer(const Vector &vecTracerSrc, const trace_t &tr,
                          int iTracerType);
  virtual int GetTracerAttachment(void);
  virtual int BloodColor();
  virtual const char *GetTracerType();
  virtual void Spawn(void);
  virtual void SpawnClientEntity(void);
  virtual void Precache(void);
  virtual void Activate();
  virtual void ParseMapData(CEntityMapData *mapData);
  virtual bool KeyValue(const char *szKeyName, const char *szValue);
  virtual bool KeyValue(const char *szKeyName, float flValue);
  virtual bool KeyValue(const char *szKeyName, const Vector &vecValue);
  virtual bool GetKeyValue(const char *szKeyName, char *szValue, int iMaxLen);
  virtual bool Init(int entnum, int iSerialNum);
  IClientUnknown *GetIClientUnknown() { return this; }
  virtual C_BaseAnimating *GetBaseAnimating();
  virtual void SetClassname(const char *className);
  string_t m_iClassname;

public:
  virtual void SetRefEHandle(const CBaseHandle &handle);
  virtual const CBaseHandle &GetRefEHandle() const;
  virtual void RecordToolMessage();
  virtual void Release();
  virtual ICollideable *GetCollideable();
  virtual IClientNetworkable *GetClientNetworkable();
  virtual IClientRenderable *GetClientRenderable();
  virtual IClientEntity *GetIClientEntity();
  virtual C_BaseEntity *GetBaseEntity();
  virtual IClientThinkable *GetClientThinkable();

public:
  virtual const Vector &GetRenderOrigin(void);
  virtual const QAngle &GetRenderAngles(void);
  virtual Vector GetObserverCamOrigin(void);
  virtual const matrix3x4_t &RenderableToWorldTransform();
  virtual bool IsTransparent(void);
  virtual bool IsTwoPass(void);
  virtual bool UsesPowerOfTwoFrameBufferTexture();
  virtual bool UsesFullFrameBufferTexture();
  virtual bool IgnoresZBuffer(void) const;
  virtual const model_t *GetModel(void) const;
  virtual int DrawModel(int flags);
  virtual void ComputeFxBlend(void);
  virtual int GetFxBlend(void);
  virtual bool LODTest();
  virtual void GetRenderBounds(Vector &mins, Vector &maxs);
  virtual IPVSNotify *GetPVSNotifyInterface();
  virtual void GetRenderBoundsWorldspace(Vector &absMins, Vector &absMaxs);
  virtual void GetShadowRenderBounds(Vector &mins, Vector &maxs,
                                     ShadowType_t shadowType);
  virtual void GetColorModulation(float *color);
  virtual void OnThreadedDrawSetup();

public:
  virtual bool TestCollision(const Ray_t &ray, unsigned int fContentsMask,
                             trace_t &tr);
  virtual bool TestHitboxes(const Ray_t &ray, unsigned int fContentsMask,
                            trace_t &tr);
  virtual float GetAttackDamageScale(void);

public:
  virtual void NotifyShouldTransmit(ShouldTransmitState_t state);
  virtual void PreDataUpdate(DataUpdateType_t updateType);
  virtual void PostDataUpdate(DataUpdateType_t updateType);
  virtual void OnDataUnchangedInPVS();
  virtual void ValidateModelIndex(void);
  virtual void SetDormant(bool bDormant);
  virtual bool IsDormant(void);
  virtual void SetDestroyedOnRecreateEntities(void);
  virtual int GetEFlags() const;
  virtual void SetEFlags(int iEFlags);
  virtual int entindex(void) const;
  virtual void ReceiveMessage(int classID, bf_read &msg);
  virtual void *GetDataTableBasePtr();

public:
  virtual void ClientThink();
  virtual ClientThinkHandle_t GetThinkHandle();
  virtual void SetThinkHandle(ClientThinkHandle_t hThink);

public:
  VarMapping_t m_VarMap;

public:
  virtual bool ShouldSavePhysics();
  virtual void OnSave();
  virtual void OnRestore();
  virtual int ObjectCaps(void);
  virtual int Save(ISave &save);
  virtual int Restore(IRestore &restore);

public:
  virtual bool CreateVPhysics();

public:
  virtual void VPhysicsDestroyObject(void);
  virtual void VPhysicsUpdate(IPhysicsObject *pPhysics);
  inline IPhysicsObject *VPhysicsGetObject(void) const {
    return m_pPhysicsObject;
  }
  virtual int VPhysicsGetObjectList(IPhysicsObject **pList, int listMax);
  virtual bool VPhysicsIsFlesh(void);

public:
  virtual bool SetupBones(matrix3x4_t *pBoneToWorldOut, int nMaxBones,
                          int boneMask, float currentTime);
  virtual void SetupWeights(const matrix3x4_t *pBoneToWorld,
                            int nFlexWeightCount, float *pFlexWeights,
                            float *pFlexDelayedWeights);
  virtual bool UsesFlexDelayedWeights();
  virtual void DoAnimationEvents(void);
  virtual void AddEntity(void);
  virtual const Vector &GetAbsOrigin(void) const;
  virtual const QAngle &GetAbsAngles(void) const;
  virtual const Vector &GetPrevLocalOrigin() const;
  virtual const QAngle &GetPrevLocalAngles() const;
  virtual int CalcOverrideModelIndex();
  virtual const Vector &WorldAlignMins() const;
  virtual const Vector &WorldAlignMaxs() const;
  virtual const Vector &WorldSpaceCenter() const;
  virtual void ComputeWorldSpaceSurroundingBox(Vector *pVecWorldMins,
                                               Vector *pVecWorldMaxs);
  virtual float GetHealthBarHeightOffset() const;
  virtual SolidType_t GetSolid(void) const;
  virtual int GetSolidFlags(void) const;
  virtual class CMouthInfo *GetMouth(void);
  virtual bool GetSoundSpatialization(SpatializationInfo_t &info);
  virtual int LookupAttachment(const char *pAttachmentName);
  virtual bool GetAttachment(int number, matrix3x4_t &matrix);
  virtual bool GetAttachment(int number, Vector &origin);
  virtual bool GetAttachment(int number, Vector &origin, QAngle &angles);
  virtual bool GetAttachmentVelocity(int number, Vector &originVel,
                                     Quaternion &angleVel);
  virtual C_Team *GetTeam(void) const;
  virtual int GetTeamNumber(void) const;
  virtual void ChangeTeam(int iTeamNum);
  virtual int GetRenderTeamNumber(void);
  virtual bool InSameTeam(const C_BaseEntity *pEntity) const;
  virtual bool InLocalTeam(void);
  virtual bool IsValidIDTarget(void);
  virtual const char *GetIDString(void);
  virtual void ModifyEmitSoundParams(EmitSound_t &params);

public:
  virtual bool InitializeAsClientEntity(const char *pszModelName,
                                        RenderGroup_t renderGroup);
  virtual void Simulate();
  virtual void OnDataChanged(DataUpdateType_t type);
  virtual void OnPreDataChanged(DataUpdateType_t type);
  virtual IClientVehicle *GetClientVehicle();
  virtual void GetAimEntOrigin(IClientEntity *pAttachedTo, Vector *pAbsOrigin,
                               QAngle *pAbsAngles);
  virtual const Vector &GetOldOrigin();
  virtual RenderGroup_t GetRenderGroup();
  virtual void GetToolRecordingState(KeyValues *msg);
  virtual void CleanupToolRecordingState(KeyValues *msg);
  virtual CollideType_t GetCollideType(void);
  virtual bool ShouldDraw();
  virtual void UpdateVisibility();
  virtual bool IsSelfAnimating();
  virtual void OnLatchInterpolatedVariables(int flags);
  virtual CStudioHdr *OnNewModel();
  virtual void OnNewParticleEffect(const char *pszParticleName,
                                   CNewParticleEffect *pNewParticleEffect);
  virtual void ResetLatched();
  virtual bool Interpolate(float currentTime);
  virtual bool IsSubModel(void);
  virtual void CreateLightEffects(void);
  virtual void Clear(void);
  virtual int DrawBrushModel(bool bTranslucent, int nFlags, bool bTwoPass);
  virtual float GetTextureAnimationStartTime();
  virtual void TextureAnimationWrapped();
  virtual void SetNextClientThink(float nextThinkTime);
  virtual void SetHealth(int iHealth);
  virtual int GetHealth() const;
  virtual int GetMaxHealth() const;
  virtual bool IsVisibleToTargetID(void) const;
  virtual bool IsHealthBarVisible(void) const;
  virtual ShadowType_t ShadowCastType();
  virtual bool ShouldReceiveProjectedTextures(int flags);
  virtual bool IsShadowDirty();
  virtual void MarkShadowDirty(bool bDirty);
  virtual IClientRenderable *GetShadowParent();
  virtual IClientRenderable *FirstShadowChild();
  virtual IClientRenderable *NextShadowPeer();
  virtual void AddDecal(const Vector &rayStart, const Vector &rayEnd,
                        const Vector &decalCenter, int hitbox, int decalIndex,
                        bool doTrace, trace_t &tr,
                        int maxLODToDecal = ADDDECAL_TO_ALL_LODS);
  virtual void AddColoredDecal(const Vector &rayStart, const Vector &rayEnd,
                               const Vector &decalCenter, int hitbox,
                               int decalIndex, bool doTrace, trace_t &tr,
                               Color cColor,
                               int maxLODToDecal = ADDDECAL_TO_ALL_LODS);
  float ProxyRandomValue() const { return m_flProxyRandomValue; }
  float SpawnTime() const { return m_flSpawnTime; }
  virtual bool IsClientCreated(void) const;
  virtual void UpdateOnRemove(void);
  virtual void SUB_Remove(void);
  virtual void SetPredictable(bool state);
  virtual bool PredictionErrorShouldResetLatchedForAllPredictables(void);
  enum {
    SLOT_ORIGINALDATA = -1,
  };
  virtual int RestoreData(const char *context, int slot, int type);
  virtual char const *DamageDecal(int bitsDamageType, int gameMaterial);
  virtual void DecalTrace(trace_t *pTrace, char const *decalName);
  virtual void ImpactTrace(trace_t *pTrace, int iDamageType,
                           const char *pCustomImpactName);
  virtual bool ShouldPredict(void);
  void (C_BaseEntity::*m_pfnThink)(void);
  virtual void Think(void);
  enum {
    VISUALIZE_COLLISION_BOUNDS = 0x1,
    VISUALIZE_SURROUNDING_BOUNDS = 0x2,
    VISUALIZE_RENDER_BOUNDS = 0x4,
  };

public:
  virtual bool CanBePoweredUp(void);
  virtual bool AttemptToPowerup(int iPowerup, float flTime, float flAmount = 0,
                                C_BaseEntity *pAttacker = NULL,
                                CDamageModifier *pDamageModifier = NULL);
  virtual bool IsCurrentlyTouching(void) const;
  virtual void StartTouch(C_BaseEntity *pOther);
  virtual void Touch(C_BaseEntity *pOther);
  virtual void EndTouch(C_BaseEntity *pOther);
  void (C_BaseEntity::*m_pfnTouch)(C_BaseEntity *pOther);

public:
  virtual unsigned int PhysicsSolidMaskForEntity(void) const;

protected:
  enum thinkmethods_t {
    THINK_FIRE_ALL_FUNCTIONS,
    THINK_FIRE_BASE_ONLY,
    THINK_FIRE_ALL_BUT_BASE,
  };

public:
  virtual void PhysicsSimulate(void);
  virtual bool IsAlive(void);
  bool IsInWorld(void) { return true; }
  virtual bool IsPlayer(void) const;
  virtual bool IsBaseCombatCharacter(void);
  virtual C_BaseCombatCharacter *MyCombatCharacterPointer(void);
  virtual bool IsNPC(void);
  virtual bool IsNextBot();
  virtual bool IsBaseObject(void) const;
  virtual bool IsBaseCombatWeapon(void) const;
  virtual class C_BaseCombatWeapon *MyCombatWeaponPointer();
  virtual bool IsCombatItem(void) const;
  virtual bool IsBaseTrain(void) const;
  virtual Vector EyePosition(void);
  virtual const QAngle &EyeAngles(void);
  virtual const QAngle &LocalEyeAngles(void);
  virtual Vector EarPosition(void);
  virtual bool ShouldCollide(int collisionGroup, int contentsMask) const;
  virtual const Vector &GetViewOffset() const;
  virtual void SetViewOffset(const Vector &v);
  virtual int GetBody();
  virtual int GetSkin();
  float GetCreateTime() { return m_flCreateTime; }
  void SetCreateTime(float flCreateTime) { m_flCreateTime = flCreateTime; }
  virtual void ClientAdjustStartSoundParams(EmitSound_t &params);
  virtual void ClientAdjustStartSoundParams(StartSoundParams_t &params);
  virtual ModelInstanceHandle_t GetModelInstance();
  void SetModelInstance(ModelInstanceHandle_t hInstance) {
    m_ModelInstance = hInstance;
  }
  virtual ClientShadowHandle_t GetShadowHandle() const;
  virtual ClientRenderHandle_t &RenderHandle();
  virtual void CreateModelInstance();
  inline IHasAttributes *GetHasAttributesInterfacePtr() const {
    return m_pAttributes;
  }

protected:
  IHasAttributes *m_pAttributes;
  virtual bool ShouldInterpolate();
  float GetLastMessageTime() const { return m_flLastMessageTime; }
  virtual unsigned char GetClientSideFade();

protected:
  enum { INTERPOLATE_STOP = 0, INTERPOLATE_CONTINUE };

public:
  virtual void BoneMergeFastCullBloat(Vector &localMins, Vector &localMaxs,
                                      const Vector &thisEntityMins,
                                      const Vector &thisEntityMaxs) const;

public:
  int index;
  unsigned char m_nRenderFX;
  unsigned char m_nRenderFXBlend;
  unsigned short m_EntClientFlags;
  CNetworkColor32(m_clrRender);

private:
  const model_t *model;

public:
  float m_flAnimTime;
  float m_flOldAnimTime;
  float m_flSimulationTime;
  float m_flOldSimulationTime;
  float m_flCreateTime;
  byte m_ubInterpolationFrame;
  byte m_ubOldInterpolationFrame;

private:
  int m_fEffects;
  unsigned char m_nRenderMode;
  unsigned char m_nOldRenderMode;

public:
  ClientRenderHandle_t m_hRender;
  bool m_bReadyToDraw;
  int m_nNextThinkTick;
  int m_nLastThinkTick;
  short m_nModelIndex;
#ifdef TF_CLIENT_DLL
  int m_nModelIndexOverrides[MAX_VISION_MODES];
#endif
  char m_takedamage;
  char m_lifeState;
  int m_iHealth;
  float m_flSpeed;
  int m_iTeamNum;
#if !defined(NO_ENTITY_PREDICTION)
  CPredictableId m_PredictableID;
  PredictionContext *m_pPredictionContext;
#endif
  int touchStamp;
  virtual bool OnPredictedEntityRemove(bool isbeingremoved,
                                       C_BaseEntity *predicted);
  virtual bool GetShadowCastDistance(float *pDist,
                                     ShadowType_t shadowType) const;
  virtual bool GetShadowCastDirection(Vector *pDirection,
                                      ShadowType_t shadowType) const;
  virtual C_BaseEntity *GetShadowUseOtherEntity(void) const;
  virtual void SetShadowUseOtherEntity(C_BaseEntity *pEntity);
  virtual bool AddRagdollToFadeQueue(void);
  virtual bool IsDeflectable();

protected:
  int m_nFXComputeFrame;
  CBaseHandle m_RefEHandle;

private:
#ifndef NO_TOOLFRAMEWORK
  bool m_bEnabledInToolView;
  bool m_bToolRecording;
  HTOOLHANDLE m_ToolHandle;
  int m_nLastRecordedFrame;
  bool m_bRecordInTools;
#endif

protected:
  IPhysicsObject *m_pPhysicsObject;
#if !defined(NO_ENTITY_PREDICTION)
  bool m_bPredictionEligible;
#endif
  int m_nSimulationTick;
  CUtlVector<thinkfunc_t> m_aThinkFunctions;
  int m_iCurrentThinkContext;
  Vector m_vecViewOffset;
#if defined(SIXENSE)
  Vector m_vecEyeOffset;
  QAngle m_EyeAngleOffset;
#endif
  virtual int GetStudioBody(void);

private:
  virtual void PerformCustomPhysics(Vector *pNewPosition, Vector *pNewVelocity,
                                    QAngle *pNewAngles,
                                    QAngle *pNewAngVelocity);
  Vector m_vecVelocity;
  CInterpolatedVar<Vector> m_iv_vecVelocity;
  Vector m_vecAbsVelocity;
  QAngle m_vecAngVelocity;
#if !defined(NO_ENTITY_PREDICTION)
  bool m_bDormantPredictable;
  int m_nIncomingPacketEntityBecameDormant;
#endif
  float m_flSpawnTime;
  float m_flLastMessageTime;
  Vector m_vecBaseVelocity;
  float m_flGravity;
  ModelInstanceHandle_t m_ModelInstance;
  ClientShadowHandle_t m_ShadowHandle;
  float m_flProxyRandomValue;
  ClientThinkHandle_t m_hThink;
  int m_iEFlags;
  unsigned char m_MoveType;
  unsigned char m_MoveCollide;
  unsigned char m_iParentAttachment;
  unsigned char m_iOldParentAttachment;
  unsigned char m_nWaterLevel;
  unsigned char m_nWaterType;
  bool m_bDormant;
  bool m_bPredictable;
  CHandle<C_BaseEntity> m_pMoveParent;
  CHandle<C_BaseEntity> m_pMoveChild;
  CHandle<C_BaseEntity> m_pMovePeer;
  CHandle<C_BaseEntity> m_pMovePrevPeer;
  CHandle<C_BaseEntity> m_hNetworkMoveParent;
  CHandle<C_BaseEntity> m_hOldMoveParent;
  string_t m_ModelName;
  CNetworkVarEmbedded(CCollisionProperty, m_Collision);
  CNetworkVarEmbedded(CParticleProperty, m_Particles);
  float m_flElasticity;
  float m_flShadowCastDistance;
  EHANDLE m_ShadowDirUseOtherEntity;
  EHANDLE m_hGroundEntity;
  float m_flGroundChangeTime;
  float m_flFriction;
  Vector m_vecAbsOrigin;
  QAngle m_angAbsRotation;
  Vector m_vecOldOrigin;
  QAngle m_vecOldAngRotation;
  Vector m_vecOrigin;
  CInterpolatedVar<Vector> m_iv_vecOrigin;
  QAngle m_angRotation;
  CInterpolatedVar<QAngle> m_iv_angRotation;
  matrix3x4_t m_rgflCoordinateFrame;
  Vector m_vecNetworkOrigin;
  QAngle m_angNetworkAngles;
  int m_fFlags;
  int m_CollisionGroup;
#if !defined(NO_ENTITY_PREDICTION)
  byte *m_pIntermediateData[MULTIPLAYER_BACKUP];
  byte *m_pOriginalData;
  int m_nIntermediateDataCount;
  bool m_bIsPlayerSimulated;
#endif
  CNetworkVar(bool, m_bSimulatedEveryTick);
  CNetworkVar(bool, m_bAnimatedEveryTick);
  CNetworkVar(bool, m_bAlternateSorting);
  unsigned char m_iTextureFrameIndex;
  unsigned char m_fBBoxVisFlags;
  int m_DataChangeEventRef;
#if !defined(NO_ENTITY_PREDICTION)
  CHandle<CBasePlayer> m_hPlayerSimulationOwner;
#endif
  EHANDLE m_hOwnerEntity;
  EHANDLE m_hEffectEntity;
  int m_fDataObjectTypes;
  AimEntsListHandle_t m_AimEntsListHandle;
  int m_nCreationTick;

public:
  float m_fRenderingClipPlane[4];
  bool m_bEnableRenderingClipPlane;
  virtual float *GetRenderClipPlane(void);

protected:
  unsigned short m_InterpolationListEntry;
  unsigned short m_TeleportListEntry;
  CThreadFastMutex m_CalcAbsolutePositionMutex;
  CThreadFastMutex m_CalcAbsoluteVelocityMutex;
#ifdef TF_CLIENT_DLL

public:
  virtual bool ValidateEntityAttachedToPlayer(bool &bShouldRetry);

protected:
  bool m_bValidatedOwner;
  bool m_bDeemedInvalid;
  bool m_bWasDeemedInvalid;
  RenderMode_t m_PreviousRenderMode;
  color32 m_PreviousRenderColor;
#endif

private:
  bool m_bOldShouldDraw;

public:
  int GetFlags(void) const { return m_fFlags; }

  int GetIntermediateDataSize();

  // Static members of the original class. To use one, uncomment it (and its
  // field) here, then define both in one of your source files.

  // static bool m_bAllowPrecache;
  // static bool IsPrecacheAllowed();
  // static void SetAllowPrecache( bool allow );

  static int m_nPredictionRandomSeed;
  static int GetPredictionRandomSeed(bool bUseUnSyncedServerPlatTime = false);
  static void SetPredictionRandomSeed(const CUserCmd *cmd);

  static C_BasePlayer *m_pPredictionPlayer;
  static C_BasePlayer *GetPredictionPlayer(void);
  static void SetPredictionPlayer(C_BasePlayer *player);

  // static bool s_bAbsQueriesValid;
  // static void SetAbsQueriesValid( bool bValid );
  // static bool IsAbsQueriesValid( void );

  // static bool s_bAbsRecomputationEnabled;
  // static void PushEnableAbsRecomputations( bool bEnable );
  // static void PopEnableAbsRecomputations();
  // static void EnableAbsRecomputations( bool bEnable );
  // static bool IsAbsRecomputationsEnabled( void );

  // static bool s_bInterpolate;
  // static bool IsInterpolationEnabled();

  // No accessor in the original; read by the touch functions.
  // static bool sm_bDisableTouchFuncs;
};

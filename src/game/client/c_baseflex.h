#pragma once
#include "c_baseanimatingoverlay.h"
#include "localflexcontroller.h"
#include "tier1/utlrbtree.h"

class CSceneEventInfo;
class CChoreoScene;
class CChoreoEvent;
class CChoreoActor;

#define CBaseFlex C_BaseFlex

enum {
  PHONEME_CLASS_WEAK = 0,
  PHONEME_CLASS_NORMAL,
  PHONEME_CLASS_STRONG,
  NUM_PHONEME_CLASSES
};

struct FS_LocalToGlobal_t {
  const flexsettinghdr_t *m_Key;
  int m_nCount;
  int *m_Mapping;
};

class IHasLocalToGlobalFlexSettings {
public:
  virtual void EnsureTranslations(const flexsettinghdr_t *pSettinghdr) = 0;
};

struct Emphasized_Phoneme {
  char classname[64];
  bool required;
  bool basechecked;
  const flexsettinghdr_t *base;
  const flexsetting_t *exp;
  bool valid;
  float amount;
};

class C_BaseFlex : public C_BaseAnimatingOverlay,
                   public IHasLocalToGlobalFlexSettings {
  // DECLARE_CLASS( C_BaseFlex, C_BaseAnimatingOverlay );

public:
  DECLARE_CLIENTCLASS();
  DECLARE_PREDICTABLE();
  DECLARE_INTERPOLATION();
  C_BaseFlex();
  virtual ~C_BaseFlex();
  virtual void Spawn();
  virtual void InitPhonemeMappings();
  virtual CStudioHdr *OnNewModel(void);
  virtual void StandardBlendingRules(CStudioHdr *hdr, Vector pos[],
                                     Quaternion q[], float currentTime,
                                     int boneMask);
  virtual void OnThreadedDrawSetup();
  virtual void BuildTransformations(CStudioHdr *pStudioHdr, Vector *pos,
                                    Quaternion q[],
                                    const matrix3x4_t &cameraTransform,
                                    int boneMask, CBoneBitList &boneComputed);
  virtual void SetupWeights(const matrix3x4_t *pBoneToWorld,
                            int nFlexWeightCount, float *pFlexWeights,
                            float *pFlexDelayedWeights);
  virtual bool SetupGlobalWeights(const matrix3x4_t *pBoneToWorld,
                                  int nFlexWeightCount, float *pFlexWeights,
                                  float *pFlexDelayedWeights);
  virtual void SetupLocalWeights(const matrix3x4_t *pBoneToWorld,
                                 int nFlexWeightCount, float *pFlexWeights,
                                 float *pFlexDelayedWeights);
  virtual bool UsesFlexDelayedWeights();
  virtual Vector SetViewTarget(CStudioHdr *pStudioHdr);
  virtual bool GetSoundSpatialization(SpatializationInfo_t &info);
  virtual void GetToolRecordingState(KeyValues *msg);

public:
  Vector m_viewtarget;
  CInterpolatedVar<Vector> m_iv_viewtarget;
  float m_flexWeight[MAXSTUDIOFLEXCTRL];
  CInterpolatedVarArray<float, MAXSTUDIOFLEXCTRL> m_iv_flexWeight;
  int m_blinktoggle;

public:
  virtual bool StartSceneEvent(CSceneEventInfo *info, CChoreoScene *scene,
                               CChoreoEvent *event, CChoreoActor *actor,
                               C_BaseEntity *pTarget);
  virtual void ProcessSceneEvents(bool bFlexEvents);
  virtual bool ProcessSceneEvent(bool bFlexEvents, CSceneEventInfo *info,
                                 CChoreoScene *scene, CChoreoEvent *event);
  virtual bool ProcessSequenceSceneEvent(CSceneEventInfo *info,
                                         CChoreoScene *scene,
                                         CChoreoEvent *event);
  virtual bool ClearSceneEvent(CSceneEventInfo *info, bool fastKill,
                               bool canceled);
  virtual bool CheckSceneEventCompletion(CSceneEventInfo *info,
                                         float currenttime, CChoreoScene *scene,
                                         CChoreoEvent *event);
  virtual void EnsureTranslations(const flexsettinghdr_t *pSettinghdr);

private:
  CUtlVector<CSceneEventInfo> m_SceneEvents;
  CUtlVector<CChoreoScene *> m_ActiveChoreoScenes;

private:
  CUtlRBTree<FS_LocalToGlobal_t, unsigned short> m_LocalToGlobal;
  float m_blinktime;
  int m_prevblinktoggle;
  int m_iBlink;
  LocalFlexController_t m_iEyeUpdown;
  LocalFlexController_t m_iEyeRightleft;
  bool m_bSearchedForEyeFlexes;
  int m_iMouthAttachment;
  float m_flFlexDelayTime;
  float *m_flFlexDelayedWeight;
  int m_cFlexDelayedWeight;

protected:
  Emphasized_Phoneme m_PhonemeClasses[NUM_PHONEME_CLASSES];

private:
  C_BaseFlex(const C_BaseFlex &);
#ifdef HL2_CLIENT_DLL

public:
  Vector m_vecLean;
  CInterpolatedVar<Vector> m_iv_vecLean;
  Vector m_vecShift;
  CInterpolatedVar<Vector> m_iv_vecShift;
#endif
};

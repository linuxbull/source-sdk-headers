#pragma once
#include "c_baseplayer.h"
#include "iprediction.h"
#include "mathlib/vector.h"

class CMoveData;
class CUserCmd;
class IMoveHelper;

class CPrediction : public IPrediction {

public:
  DECLARE_CLASS(CPrediction, IPrediction);
  CPrediction(void);
  virtual ~CPrediction(void);
  virtual void Init(void);
  virtual void Shutdown(void);

public:
  virtual void Update(int startframe, bool validframe,
                      int incoming_acknowledged, int outgoing_command);
  virtual void OnReceivedUncompressedPacket(void);
  virtual void PreEntityPacketReceived(int commands_acknowledged,
                                       int current_world_update_packet);
  virtual void PostEntityPacketReceived(void);
  virtual void PostNetworkDataReceived(int commands_acknowledged);
  virtual bool InPrediction(void) const;
  virtual bool IsFirstTimePredicted(void) const;
#if !defined(NO_ENTITY_PREDICTION)
  virtual int GetIncomingPacketNumber(void) const;
#endif
  float GetIdealPitch(void) const { return m_flIdealPitch; }
  virtual void GetViewOrigin(Vector &org);
  virtual void SetViewOrigin(Vector &org);
  virtual void GetViewAngles(QAngle &ang);
  virtual void SetViewAngles(QAngle &ang);
  virtual void GetLocalViewAngles(QAngle &ang);
  virtual void SetLocalViewAngles(QAngle &ang);
  virtual void RunCommand(C_BasePlayer *player, CUserCmd *ucmd,
                          IMoveHelper *moveHelper);

  // protected:
  virtual void SetupMove(C_BasePlayer *player, CUserCmd *ucmd,
                         IMoveHelper *pHelper, CMoveData *move);
  virtual void FinishMove(C_BasePlayer *player, CUserCmd *ucmd,
                          CMoveData *move);
  virtual void SetIdealPitch(C_BasePlayer *player, const Vector &origin,
                             const QAngle &angles, const Vector &viewheight);

  // private:
  virtual void _Update(bool received_new_world_update, bool validframe,
                       int incoming_acknowledged, int outgoing_command);
#if !defined(NO_ENTITY_PREDICTION)

  // protected:
  CHandle<C_BaseEntity> m_hLastGround;

  // private:
  bool m_bInPrediction;
  bool m_bFirstTimePredicted;
  bool m_bOldCLPredictValue;
  bool m_bEnginePaused;
  int m_nPreviousStartFrame;
  int m_nCommandsPredicted;
  int m_nServerCommandsAcknowledged;
  int m_bPreviousAckHadErrors;
  int m_bPreviousAckErrorTriggersFullLatchReset;
  CUtlVector<CHandle<CBaseEntity>> m_EntsWithPredictionErrorsInLastAck;
  int m_nIncomingPacketNumber;
#endif
  float m_flIdealPitch;
};

extern CPrediction *prediction;

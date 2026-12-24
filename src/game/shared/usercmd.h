#pragma once
#include "mathlib/vector.h"
#include "tier0/basetypes.h"
#include "tier1/utlvector.h"

class CEntityGroundContact {
public:
  int entindex;
  float minheight;
  float maxheight;
};

class CUserCmd {
public:
  CUserCmd();
  virtual ~CUserCmd();

  // User-provided in the original.
  CUserCmd &operator=(const CUserCmd &src);
  CUserCmd(const CUserCmd &src);

  int command_number;
  int tick_count;
  QAngle viewangles;
  float forwardmove;
  float sidemove;
  float upmove;
  int buttons;
  byte impulse;
  int weaponselect;
  int weaponsubtype;
  int random_seed;
#ifdef GAME_DLL
  int server_random_seed;
#endif
  short mousedx;
  short mousedy;
  bool hasbeenpredicted;
#if defined(HL2_DLL) || defined(HL2_CLIENT_DLL)
  CUtlVector<CEntityGroundContact> entitygroundcontact;
#endif
};

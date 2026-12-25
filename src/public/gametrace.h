#pragma once
#include "cmodel.h"

class C_BaseEntity;
class CBaseEntity;
struct edict_t;

class CGameTrace : public CBaseTrace
{
public:
	bool DidHitWorld() const;
	bool DidHitNonWorldEntity() const;
	int GetEntityIndex() const;
	bool DidHit() const;
#if defined( ENGINE_DLL )
	void SetEdict( edict_t *pEdict );
	edict_t* GetEdict() const;
#endif
public:
	float		fractionleftsolid;
	csurface_t	surface;
	int			hitgroup;
	short		physicsbone;
#if defined( CLIENT_DLL )
		C_BaseEntity *m_pEnt;
#else
		CBaseEntity *m_pEnt;
#endif
	int			hitbox;
	CGameTrace() = default;
};

typedef CGameTrace trace_t;

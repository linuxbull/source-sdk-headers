#pragma once
#include "networkvar.h"
#include "predictable_entity.h"
#include "tier1/utlvector.h"

class C_BaseEntity;
#ifndef CBaseEntity
#define CBaseEntity C_BaseEntity
#endif
class CNewParticleEffect;
struct ParticleEffectList_t;

class CParticleProperty
{
	DECLARE_CLASS_NOBASE( CParticleProperty );
	DECLARE_EMBEDDED_NETWORKVAR();
	DECLARE_PREDICTABLE();
	DECLARE_DATADESC();

public:
	CParticleProperty();
	~CParticleProperty();

	CBaseEntity			*GetOuter( void ) { return m_pOuter; }

private:
	CBaseEntity *m_pOuter;
	CUtlVector<ParticleEffectList_t>	m_ParticleEffects;
	int			m_iDormancyChangedAtFrame;

	friend class C_BaseEntity;
};

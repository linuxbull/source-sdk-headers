#pragma once
#include "networkvar.h"
#include "predictable_entity.h"
#include "engine/ICollideable.h"
#include "mathlib/mathlib.h"
#include "ispatialpartition.h"

class C_BaseEntity;
#ifndef CBaseEntity
#define CBaseEntity C_BaseEntity
#endif
class IHandleEntity;

enum SurroundingBoundsType_t
{
	USE_OBB_COLLISION_BOUNDS = 0,
	USE_BEST_COLLISION_BOUNDS,		// Always use the best bounds (most expensive)
	USE_HITBOXES,
	USE_SPECIFIED_BOUNDS,
	USE_GAME_CODE,
	USE_ROTATION_EXPANDED_BOUNDS,
	USE_COLLISION_BOUNDS_NEVER_VPHYSICS,

	SURROUNDING_TYPE_BIT_COUNT = 3
};

class CCollisionProperty : public ICollideable
{
	DECLARE_CLASS_NOBASE( CCollisionProperty );
	DECLARE_EMBEDDED_NETWORKVAR();
	DECLARE_PREDICTABLE();

#ifdef GAME_DLL
	DECLARE_DATADESC();
#endif

public:
	CCollisionProperty();
	~CCollisionProperty();

	// Methods of ICollideable
	virtual IHandleEntity	*GetEntityHandle();
 	virtual const Vector&	OBBMinsPreScaled() const;
	virtual const Vector&	OBBMaxsPreScaled() const;
	virtual const Vector&	OBBMins() const;
	virtual const Vector&	OBBMaxs() const;
	virtual void			WorldSpaceTriggerBounds( Vector *pVecWorldMins, Vector *pVecWorldMaxs ) const;
	virtual bool			TestCollision( const Ray_t &ray, unsigned int fContentsMask, trace_t& tr );
	virtual bool			TestHitboxes( const Ray_t &ray, unsigned int fContentsMask, trace_t& tr );
	virtual int				GetCollisionModelIndex();
	virtual const model_t*	GetCollisionModel();
	virtual const Vector&	GetCollisionOrigin() const;
	virtual const QAngle&	GetCollisionAngles() const;
	virtual const matrix3x4_t&	CollisionToWorldTransform() const;
	virtual SolidType_t		GetSolid() const;
	virtual int				GetSolidFlags() const;
	virtual IClientUnknown*	GetIClientUnknown();
	virtual int				GetCollisionGroup() const;
	virtual void			WorldSpaceSurroundingBounds( Vector *pVecMins, Vector *pVecMaxs );
	virtual bool			ShouldTouchTrigger( int triggerSolidFlags ) const;
	virtual const matrix3x4_t *GetRootParentToWorldTransform() const;

public:
	unsigned short	GetPartitionHandle() const	{ return m_Partition; }
	float			BoundingRadius() const		{ return m_flRadius; }

private:
	CBaseEntity *m_pOuter;

	CNetworkVector( m_vecMinsPreScaled );
	CNetworkVector( m_vecMaxsPreScaled );
	CNetworkVector( m_vecMins );
	CNetworkVector( m_vecMaxs );
	float m_flRadius;

	CNetworkVar( unsigned short, m_usSolidFlags );

	// Spatial partition
	SpatialPartitionHandle_t m_Partition;
	CNetworkVar( unsigned char, m_nSurroundType );

	// One of the SOLID_ defines. Use GetSolid/SetSolid.
	CNetworkVar( unsigned char, m_nSolidType );			
	CNetworkVar( unsigned char , m_triggerBloat );
	CNetworkVar( bool, m_bUniformTriggerBloat );

	// SUCKY: We didn't use to have to store this previously
	// but storing it here means that we can network it + avoid a ton of
	// client-side mismatch problems
	CNetworkVector( m_vecSpecifiedSurroundingMinsPreScaled );
	CNetworkVector( m_vecSpecifiedSurroundingMaxsPreScaled );
	CNetworkVector( m_vecSpecifiedSurroundingMins );
	CNetworkVector( m_vecSpecifiedSurroundingMaxs );

	// Cached off world-aligned surrounding bounds
#if 0
	short	m_surroundingMins[3];
	short	m_surroundingMaxs[3];
#else
	Vector	m_vecSurroundingMins;
	Vector	m_vecSurroundingMaxs;
#endif

	// pointer to the entity's physics object (vphysics.dll)
	//IPhysicsObject	*m_pPhysicsObject;
	
	friend class CBaseEntity;
};

#pragma once
#include "shareddefs.h"
#include "c_baseflex.h"

class C_BaseCombatWeapon;
class CGlowObject;

#define CBaseCombatCharacter C_BaseCombatCharacter
#define BCC_DEFAULT_LOOK_TOWARDS_TOLERANCE 0.9f

class C_BaseCombatCharacter : public C_BaseFlex
{
	DECLARE_CLASS( C_BaseCombatCharacter, C_BaseFlex );

public:
	DECLARE_CLIENTCLASS();
	DECLARE_PREDICTABLE();
	C_BaseCombatCharacter( void );
	virtual			~C_BaseCombatCharacter( void );
	virtual void	OnPreDataChanged( DataUpdateType_t updateType );
	virtual void	OnDataChanged( DataUpdateType_t updateType );
	virtual bool	IsBaseCombatCharacter( void );
	virtual C_BaseCombatCharacter *MyCombatCharacterPointer( void );
	enum FieldOfViewCheckType { USE_FOV, DISREGARD_FOV };
	virtual bool IsLookingTowards( const CBaseEntity *target, float cosTolerance = BCC_DEFAULT_LOOK_TOWARDS_TOLERANCE ) const;
	virtual bool IsLookingTowards( const Vector &target, float cosTolerance = BCC_DEFAULT_LOOK_TOWARDS_TOLERANCE ) const;
	virtual bool IsInFieldOfView( CBaseEntity *entity ) const;
	virtual bool IsInFieldOfView( const Vector &pos ) const;
	enum LineOfSightCheckType
		{
		IGNORE_NOTHING,
		IGNORE_ACTORS
		};
	virtual bool IsLineOfSightClear( CBaseEntity *entity, LineOfSightCheckType checkType = IGNORE_NOTHING ) const;
	virtual bool IsLineOfSightClear( const Vector &pos, LineOfSightCheckType checkType = IGNORE_NOTHING, CBaseEntity *entityToIgnore = NULL ) const;
	virtual	bool		Weapon_Switch( C_BaseCombatWeapon *pWeapon, int viewmodelindex = 0 );
	virtual bool		Weapon_CanSwitchTo(C_BaseCombatWeapon *pWeapon);
	virtual C_BaseCombatWeapon	*GetActiveWeapon( void ) const;
	float				GetNextAttack() const { return m_flNextAttack; }
	void				SetNextAttack( float flWait ) { m_flNextAttack = flWait; }
	virtual int			BloodColor();
	virtual void		DoMuzzleFlash();
#ifdef GLOWS_ENABLE
	CGlowObject			*GetGlowObject( void ){ return m_pGlowEffect; }
	virtual void		GetGlowEffectColor( float *r, float *g, float *b );
	bool				IsClientSideGlowEnabled( void ){ return m_bClientSideGlowEnabled; }
#endif

public:
	float			m_flNextAttack;

protected:
#ifdef GLOWS_ENABLE
	virtual void		UpdateGlowEffect( void );
	virtual void		DestroyGlowEffect( void );
#endif
	int			m_bloodColor;

private:
	CNetworkArray( int, m_iAmmo, MAX_AMMO_TYPES );
	CHandle<C_BaseCombatWeapon>		m_hMyWeapons[MAX_WEAPONS];
	CHandle< C_BaseCombatWeapon > m_hActiveWeapon;
#ifdef GLOWS_ENABLE
	bool				m_bClientSideGlowEnabled;
	bool				m_bGlowEnabled;
	bool				m_bOldGlowEnabled;
	CGlowObject			*m_pGlowEffect;
#endif

private:
	C_BaseCombatCharacter( const C_BaseCombatCharacter & );
#ifdef INVASION_CLIENT_DLL

public:
	virtual void	Release( void );
	virtual void	SetDormant( bool bDormant );
	virtual void	OnPreDataChanged( DataUpdateType_t updateType );
	virtual void	OnDataChanged( DataUpdateType_t updateType );
	virtual void	ClientThink( void );
	virtual bool	CanBePoweredUp( void );
	virtual void	PowerupStart( int iPowerup, bool bInitial );
	virtual void	PowerupEnd( int iPowerup );

public:
	int				m_iPowerups;
	int				m_iPrevPowerups;
#endif
};

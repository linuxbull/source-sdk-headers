#pragma once
#include "datamap.h"
#include "networkvar.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"
#include "mathlib/mathlib.h"
#include "iclientrenderable.h"
#include "econ_item_constants.h"
#include "econ_item_interface.h"
#include "econ_item.h"

#define CEconItemView C_EconItemView

#if defined(TF_DLL) || defined(TF_CLIENT_DLL)
	#define ENABLE_ATTRIBUTE_CURRENCY_TRACKING	1
#else
	#define ENABLE_ATTRIBUTE_CURRENCY_TRACKING	0
#endif

class CAttributeManager;
class CEconItemDescription;
class ITexture;
class ITextureCompositor;

class CEconItemAttribute
{
	DECLARE_CLASS_NOBASE( CEconItemAttribute );
public:
	DECLARE_EMBEDDED_NETWORKVAR();

	CEconItemAttribute();

	attrib_definition_index_t	GetAttribIndex( void ) const { return m_iAttributeDefinitionIndex; }
#if ENABLE_ATTRIBUTE_CURRENCY_TRACKING
	int				GetRefundableCurrency( void ) const { return m_nRefundableCurrency; }
#endif

private:
	CNetworkVar( attrib_definition_index_t, m_iAttributeDefinitionIndex );
	CNetworkVar( float,	m_flValue );
#if ENABLE_ATTRIBUTE_CURRENCY_TRACKING
	CNetworkVar( int, m_nRefundableCurrency );
#endif
};

class CAttributeList
{
	DECLARE_CLASS_NOBASE( CAttributeList );
public:
	DECLARE_EMBEDDED_NETWORKVAR();
	DECLARE_DATADESC();

	CAttributeList();

private:
	CUtlVector<CEconItemAttribute>		m_Attributes;
	CAttributeManager		*m_pManager;
};

#if defined(CLIENT_DLL)
class CEconItemView : public CDefaultClientRenderable, public CMaterialOverrideContainer< IEconItemInterface >
#else
class CEconItemView : public CMaterialOverrideContainer< IEconItemInterface >
#endif
{
	DECLARE_CLASS_NOBASE( CEconItemView );

public:
	DECLARE_EMBEDDED_NETWORKVAR();
	DECLARE_DATADESC();

public:
	CEconItemView();
	CEconItemView( const CEconItemView &src );
	~CEconItemView();
	virtual const GameItemDefinition_t *GetItemDefinition() const;

public:
	virtual itemid_t		GetID() const;
	virtual int32			GetQuality() const;
	virtual style_index_t	GetStyle() const;
	virtual uint8			GetFlags() const;
	virtual eEconItemOrigin GetOrigin() const;
	virtual int				GetQuantity() const;
	virtual const char	   *GetCustomName() const;
	virtual const char	   *GetCustomDesc() const;
	virtual bool			GetInUse() const;
	virtual void			IterateAttributes( class IEconItemAttributeIterator *pIterator ) const OVERRIDE;
	bool					IsValid( void ) const { return m_bInitialized; }
	void					InvalidateColor() { m_bColorInit = false; }
	void					InvalidateOverrideColor() { m_bPaintOverrideInit = false; }
	void					SetInitialized( bool bInit ) { m_bInitialized = bInit; }

public:
	virtual					item_definition_index_t	GetItemDefIndex( void ) const;
	int						GetItemQuality( void ) const { return m_iEntityQuality; }
	virtual uint32					GetItemLevel( void ) const;
#ifdef CLIENT_DLL
	itemid_t			GetItemID( void ) const { uint64 iTmp = ((((int64)m_iItemIDHigh)<<32) | m_iItemIDLow); return (itemid_t)iTmp; }
#else
	itemid_t			GetItemID( void ) const { return m_iItemID; }
#endif
	virtual uint32					GetAccountID( void ) const;
	void					SetOverrideAccountID( uint32 nAccountID ) { m_iAccountID = nAccountID; }
	void					SetInventoryPosition( uint32 iPosition ) { m_iInventoryPosition = iPosition; }
	const uint32			GetInventoryPosition( void ) const { return m_iInventoryPosition; }

public:
	CAttributeList			 *GetAttributeList() { return &m_AttributeList; }
	const CAttributeList	 *GetAttributeList() const { return &m_AttributeList; }

public:
#ifdef CLIENT_DLL
	inline void					SetWeaponSkinGeneration( RTime32 nGeneration ) { m_nWeaponSkinGeneration = nGeneration; }
	inline void					SetWeaponSkinGenerationTeam( int iTeam ) { m_iLastGeneratedTeamSkin = iTeam; }
	inline void					SetWeaponSkinBaseCreateFlags( uint32 flags ) { m_unWeaponSkinBaseCreateFlags = flags; }
	inline void					SetWeaponSkinUseHighRes( bool bUseHighRes ) { m_bWeaponSkinUseHighRes = bUseHighRes; }
	inline void					SetWeaponSkinUseLowRes( bool bUseLowRes ) { m_bWeaponSkinUseLowRes = bUseLowRes; }
	inline ITexture				*GetWeaponSkinBase() const { return m_pWeaponSkinBase; }
	inline ITextureCompositor	*GetWeaponSkinBaseCompositor() const { return m_pWeaponSkinBaseCompositor; }
	inline uint32				GetWeaponSkinBaseCreateFlags() const { return m_unWeaponSkinBaseCreateFlags; }
	inline RTime32				GetWeaponSkinGeneration() const { return m_nWeaponSkinGeneration; }
	inline int					GetWeaponSkinGenerationTeam() const { return m_iLastGeneratedTeamSkin; }
	inline bool					ShouldWeaponSkinUseHighRes() const { return m_bWeaponSkinUseHighRes; }
	inline bool					ShouldWeaponSkinUseLowRes() const { return m_bWeaponSkinUseLowRes; }
#endif
	inline int					GetTeamNumber() const { return m_iTeamNumber; }
	inline void					SetTeamNumber( int iTeamNumber ) { m_iTeamNumber = iTeamNumber; }

protected:
	CNetworkVar( item_definition_index_t,	m_iItemDefinitionIndex );
	CNetworkVar( int,		m_iEntityQuality );
	CNetworkVar( uint32,	m_iEntityLevel );
	itemid_t			m_iItemID;
	CNetworkVar( uint32,	m_iItemIDHigh );
	CNetworkVar( uint32,	m_iItemIDLow );
	CNetworkVar( uint32,	m_iAccountID );
	CNetworkVar( uint32,	m_iInventoryPosition );
	CEconItemHandle			m_pNonSOEconItem;
#if defined( CLIENT_DLL )
	bool					m_bIsTradeItem;
	int						m_iEntityQuantity;
	uint8					m_unClientFlags;
	style_index_t			m_unOverrideStyle;
	eEconItemOrigin			m_unOverrideOrigin;
#endif
	bool	m_bColorInit;
	bool	m_bPaintOverrideInit;
	bool	m_bHasPaintOverride;
	float	m_flOverrideIndex;
	uint32	m_unRGB;
	uint32	m_unAltRGB;
#ifdef CLIENT_DLL
	ITexture* m_pWeaponSkinBase;
	ITextureCompositor* m_pWeaponSkinBaseCompositor;
	RTime32 m_nWeaponSkinGeneration;
	uint32	m_unWeaponSkinBaseCreateFlags;
	int		m_iLastGeneratedTeamSkin;
	bool	m_bWeaponSkinUseHighRes;
	bool	m_bWeaponSkinUseLowRes;
#endif
	CNetworkVar( int,		m_iTeamNumber );
	CNetworkVar( bool,		m_bInitialized );
#ifdef CLIENT_DLL

private:
	mutable class CEconItemDescription	*m_pDescription;
	mutable char *m_pszGrayedOutReason;
	mutable bool m_bIsToolTip = false;
	virtual const Vector&	GetRenderOrigin( void );
	virtual const QAngle&	GetRenderAngles( void );
	virtual bool			ShouldDraw( void );
	virtual bool			IsTransparent( void );
	virtual const matrix3x4_t &RenderableToWorldTransform();
	virtual void			GetRenderBounds( Vector& mins, Vector& maxs );
#endif

private:
	CNetworkVarEmbedded( CAttributeList,	m_AttributeList );
	CNetworkVarEmbedded( CAttributeList,	m_NetworkedDynamicAttributesForDemos );
	CNetworkVar( bool,		m_bOnlyIterateItemViewAttributes );
};

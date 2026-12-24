#pragma once
#include "econ_item_constants.h"
#include "materialsystem/MaterialSystemUtil.h"

class CEconItemAttributeDefinition;
class CEconItemDefinition;
class CTFItemDefinition;
class CAttribute_String;
class CAttribute_DynamicRecipeComponent;
class CAttribute_ItemSlotCriteria;
class CAttribute_WorldItemPlacement;

#if defined( TF_DLL ) || defined( TF_CLIENT_DLL )
typedef CTFItemDefinition GameItemDefinition_t;
#else
typedef CEconItemDefinition GameItemDefinition_t;
#endif

#ifndef TF_TEAM_COUNT
#define ECON_TEAM_COUNT 4
#else
#define ECON_TEAM_COUNT TF_TEAM_COUNT
#endif

class IEconItemAttributeIterator
{
public:
	virtual ~IEconItemAttributeIterator( ) { }
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, attrib_value_t value ) = 0;
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, float value ) = 0;
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, const uint64& value ) = 0;
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, const CAttribute_String& value ) = 0;
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, const CAttribute_DynamicRecipeComponent& value ) = 0;
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, const CAttribute_ItemSlotCriteria& value ) = 0;
	virtual bool OnIterateAttributeValue( const CEconItemAttributeDefinition *pAttrDef, const CAttribute_WorldItemPlacement& value ) = 0;
};

class IEconItemInterface
{
public:
	virtual ~IEconItemInterface() { }
	virtual bool IsTradable() const;
	virtual int  GetUntradabilityFlags() const;
	virtual bool IsCommodity() const;
	virtual bool IsUsableInCrafting() const;
	virtual bool IsMarketable() const;
	virtual const GameItemDefinition_t *GetItemDefinition() const = 0;
	virtual itemid_t		GetID() const = 0;
	virtual uint32			GetAccountID() const = 0;
	virtual int32			GetQuality() const = 0;
	virtual style_index_t	GetStyle() const = 0;
	virtual uint8			GetFlags() const = 0;
	virtual eEconItemOrigin GetOrigin() const = 0;
	virtual int				GetQuantity() const = 0;
	virtual uint32			GetItemLevel() const = 0;
	virtual bool			GetInUse() const = 0;
	virtual const char	   *GetCustomName() const = 0;
	virtual const char	   *GetCustomDesc() const = 0;
	virtual void IterateAttributes( IEconItemAttributeIterator *pIterator ) const = 0;
	virtual item_definition_index_t GetItemDefIndex() const;
	virtual IMaterial* GetMaterialOverride( int iTeam ) = 0;
};

template <typename TBaseClass>
class CMaterialOverrideContainer : public TBaseClass
{
public:
	virtual IMaterial* GetMaterialOverride( int iTeam ) OVERRIDE;

private:
#ifdef CLIENT_DLL
	CMaterialReference m_materialOverrides[ ECON_TEAM_COUNT ];
	bool m_bInitMaterialOverride[ ECON_TEAM_COUNT ];
#endif
};

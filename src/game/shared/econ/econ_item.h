#pragma once
#include "econ_item_constants.h"
#include "gcsdk/gcclient_sharedobjectcache.h"

class CEconItem;

class CEconItemHandle : GCSDK::ISharedObjectListener
{
public:
	CEconItemHandle();
	virtual ~CEconItemHandle();

	operator CEconItem *( void ) const { return m_pItem; }
	CEconItem* operator->( void ) const { return m_pItem; }

	virtual void SODestroyed( const CSteamID & steamIDOwner, const GCSDK::CSharedObject *pObject, GCSDK::ESOCacheEvent eEvent ) OVERRIDE;
	virtual void SOCacheUnsubscribed( const CSteamID & steamIDOwner, GCSDK::ESOCacheEvent eEvent ) OVERRIDE;
	virtual void SOCreated( const CSteamID & steamIDOwner, const GCSDK::CSharedObject *pObject, GCSDK::ESOCacheEvent eEvent ) OVERRIDE;
	virtual void SOUpdated( const CSteamID & steamIDOwner, const GCSDK::CSharedObject *pObject, GCSDK::ESOCacheEvent eEvent ) OVERRIDE;
	virtual void PreSOUpdate( const CSteamID & steamIDOwner, GCSDK::ESOCacheEvent eEvent ) OVERRIDE;
	virtual void PostSOUpdate( const CSteamID & steamIDOwner, GCSDK::ESOCacheEvent eEvent ) OVERRIDE;
	virtual void SOCacheSubscribed( const CSteamID & steamIDOwner, GCSDK::ESOCacheEvent eEvent ) OVERRIDE;

private:
	CEconItem* m_pItem;
	itemid_t m_iItemID;
	CSteamID m_OwnerSteamID;
};

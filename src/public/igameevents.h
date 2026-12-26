#pragma once

#include "tier0/platform.h"
#include "tier1/interface.h"

#define INTERFACEVERSION_GAMEEVENTSMANAGER	"GAMEEVENTSMANAGER001"	
#define INTERFACEVERSION_GAMEEVENTSMANAGER2	"GAMEEVENTSMANAGER002"	


#define MAX_EVENT_NAME_LENGTH	32		
#define MAX_EVENT_BITS			9		
#define MAX_EVENT_NUMBER		(1<<MAX_EVENT_BITS)		
#define MAX_EVENT_BYTES			1024	

class KeyValues;
class CGameEvent;
class bf_write;
class bf_read;

abstract_class IGameEventVisitor2
{
public:

	virtual bool VisitLocal( const char* name, const void* value ) { return true; }
	virtual bool VisitString( const char* name, const char* value ) { return true; }
	virtual bool VisitFloat( const char* name, float value ) { return true; }
	virtual bool VisitInt( const char* name, int value ) { return true; }
	virtual bool VisitUint64( const char* name, uint64 value ) { return true; }
	virtual bool VisitWString( const char* name, const wchar_t* value ) { return true; }
	virtual bool VisitBool( const char* name, bool value ) { return true; }
};

abstract_class IGameEvent
{
public:
	virtual ~IGameEvent();
	virtual const char *GetName() const = 0;	

	virtual bool  IsReliable() const = 0; 
	virtual bool  IsLocal() const = 0; 
	virtual bool  IsEmpty(const char *keyName = NULL) = 0; 

	virtual bool  GetBool( const char *keyName = NULL, bool defaultValue = false ) const = 0;
	virtual int   GetInt( const char *keyName = NULL, int defaultValue = 0 ) const = 0;
	virtual float GetFloat( const char *keyName = NULL, float defaultValue = 0.0f ) const = 0;
	virtual const char *GetString( const char *keyName = NULL, const char *defaultValue = "" ) const = 0;

	virtual void SetBool( const char *keyName, bool value ) = 0;
	virtual void SetInt( const char *keyName, int value ) = 0;
	virtual void SetFloat( const char *keyName, float value ) = 0;
	virtual void SetString( const char *keyName, const char *value ) = 0;

	virtual uint64 GetUint64( const char *keyName = NULL, uint64 defaultValue = 0 ) const = 0;
	virtual const wchar_t *GetWString( const char *keyName = NULL, const wchar_t *defaultValue = L"" ) const = 0;
	virtual const void *GetPtr( const char *keyName = NULL ) const = 0;	

	virtual void SetUint64( const char *keyName, uint64 value ) = 0;
	virtual void SetWString( const char *keyName, const wchar_t *value ) = 0;
	virtual void SetPtr( const char *keyName, const void * value ) = 0;	

	virtual KeyValues *GetDataKeys() const = 0;

	virtual bool ForEventData( IGameEventVisitor2* event ) const = 0;
};

abstract_class IGameEventListener2
{
public:
	virtual	~IGameEventListener2( void ) {};

	virtual void FireGameEvent( IGameEvent *event ) = 0;
};

abstract_class IGameEventManager2 : public IBaseInterface
{
public:
	virtual	~IGameEventManager2( void );

	virtual int LoadEventsFromFile( const char *filename ) = 0;

	virtual void  Reset() = 0;	

	virtual bool AddListener( IGameEventListener2 *listener, const char *name, bool bServerSide ) = 0;

	virtual bool FindListener( IGameEventListener2 *listener, const char *name ) = 0;

	virtual void RemoveListener( IGameEventListener2 *listener) = 0;

	virtual IGameEvent *CreateEvent( const char *name, bool bForce = false ) = 0;

	virtual bool FireEvent( IGameEvent *event, bool bDontBroadcast = false ) = 0;

	virtual bool FireEventClientSide( IGameEvent *event ) = 0;

	virtual IGameEvent *DuplicateEvent( IGameEvent *event ) = 0;

	virtual void FreeEvent( IGameEvent *event ) = 0;

	virtual bool SerializeEvent( IGameEvent *event, bf_write *buf ) = 0;
	virtual IGameEvent *UnserializeEvent( bf_read *buf ) = 0; 
};

abstract_class IGameEventListener
{
public:
	virtual	~IGameEventListener( void ) {};

	virtual void FireGameEvent( KeyValues * event) = 0;
};

abstract_class IGameEventManager : public IBaseInterface
{
public:
	virtual	~IGameEventManager( void );

	virtual int LoadEventsFromFile( const char * filename ) = 0;

	virtual void  Reset() = 0;	

	virtual KeyValues *GetEvent(const char * name) = 0; 

	virtual bool AddListener( IGameEventListener * listener, const char * event, bool bIsServerSide ) = 0;

	virtual bool AddListener( IGameEventListener * listener, bool bIsServerSide ) = 0; 

	virtual void RemoveListener( IGameEventListener * listener) = 0;

	virtual bool FireEvent( KeyValues * event ) = 0;

	virtual bool FireEventServerOnly( KeyValues * event ) = 0;

	virtual bool FireEventClientOnly( KeyValues * event ) = 0;

	virtual bool SerializeKeyValues( KeyValues *event, bf_write *buf, CGameEvent *eventtype = NULL ) = 0;
	virtual KeyValues *UnserializeKeyValue( bf_read *msg ) = 0; 
};

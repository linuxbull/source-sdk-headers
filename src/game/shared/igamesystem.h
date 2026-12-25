#pragma once

#include "tier0/platform.h"

abstract_class IGameSystem
{
public:
	virtual char const *Name() = 0;
	virtual bool Init() = 0;
	virtual void PostInit() = 0;
	virtual void Shutdown() = 0;
	virtual void LevelInitPreEntity() = 0;
	virtual void LevelInitPostEntity() = 0;
	virtual void LevelShutdownPreClearSteamAPIContext() {};
	virtual void LevelShutdownPreEntity() = 0;
	virtual void LevelShutdownPostEntity() = 0;
	virtual void OnSave() = 0;
	virtual void OnRestore() = 0;
	virtual void SafeRemoveIfDesired() = 0;
	virtual bool IsPerFrame() = 0;
	virtual ~IGameSystem();
};

class IGameSystemPerFrame : public IGameSystem
{
public:
	virtual ~IGameSystemPerFrame();
	virtual void PreRender() = 0;
	virtual void Update( float frametime ) = 0;
	virtual void PostRender() = 0;
};

class CBaseGameSystem : public IGameSystem
{
public:
	virtual char const *Name();
	virtual bool Init();
	virtual void PostInit();
	virtual void Shutdown();
	virtual void LevelInitPreEntity();
	virtual void LevelInitPostEntity();
	virtual void LevelShutdownPreClearSteamAPIContext();
	virtual void LevelShutdownPreEntity();
	virtual void LevelShutdownPostEntity();
	virtual void OnSave();
	virtual void OnRestore();
	virtual void SafeRemoveIfDesired();
	virtual bool IsPerFrame();
private:
	virtual void PreRender();
	virtual void Update( float frametime );
	virtual void PostRender();
};

class CBaseGameSystemPerFrame : public IGameSystemPerFrame
{
public:
	virtual char const *Name();
	virtual bool Init();
	virtual void PostInit();
	virtual void Shutdown();
	virtual void LevelInitPreEntity();
	virtual void LevelInitPostEntity();
	virtual void LevelShutdownPreClearSteamAPIContext();
	virtual void LevelShutdownPreEntity();
	virtual void LevelShutdownPostEntity();
	virtual void OnSave();
	virtual void OnRestore();
	virtual void SafeRemoveIfDesired();
	virtual bool IsPerFrame();
	virtual void PreRender();
	virtual void Update( float frametime );
	virtual void PostRender();
};

class CAutoGameSystem : public CBaseGameSystem
{
public:
	CAutoGameSystem( char const *name = 0 );
	CAutoGameSystem *m_pNext;
	virtual char const *Name();
private:
	char const *m_pszName;
};

class CAutoGameSystemPerFrame : public CBaseGameSystemPerFrame
{
public:
	CAutoGameSystemPerFrame( char const *name = 0 );
	CAutoGameSystemPerFrame *m_pNext;
	virtual char const *Name();
private:
	char const *m_pszName;
};

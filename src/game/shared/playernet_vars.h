#pragma once
#include "networkvar.h"
#include "ehandle.h"

#define NUM_AUDIO_LOCAL_SOUNDS	8

class C_FogController;
#define CFogController C_FogController

struct fogparams_t
{
	DECLARE_CLASS_NOBASE( fogparams_t );
	DECLARE_EMBEDDED_NETWORKVAR();
	CNetworkVector( dirPrimary );
	CNetworkColor32( colorPrimary );
	CNetworkColor32( colorSecondary );
	CNetworkColor32( colorPrimaryLerpTo );
	CNetworkColor32( colorSecondaryLerpTo );
	CNetworkVar( float, start );
	CNetworkVar( float, end );
	CNetworkVar( float, farz );
	CNetworkVar( float, maxdensity );
	CNetworkVar( float, startLerpTo );
	CNetworkVar( float, endLerpTo );
	CNetworkVar( float, lerptime );
	CNetworkVar( float, duration );
	CNetworkVar( bool, enable );
	CNetworkVar( bool, blend );
	CNetworkVar( bool, radial );
};

struct fogplayerparams_t
{
	DECLARE_CLASS_NOBASE( fogplayerparams_t );
	DECLARE_EMBEDDED_NETWORKVAR();
	CNetworkHandle( CFogController, m_hCtrl );
	float					m_flTransitionTime;
	color32					m_OldColor;
	float					m_flOldStart;
	float					m_flOldEnd;
	color32					m_NewColor;
	float					m_flNewStart;
	float					m_flNewEnd;
	fogplayerparams_t();
};

struct sky3dparams_t
{
	DECLARE_CLASS_NOBASE( sky3dparams_t );
	DECLARE_EMBEDDED_NETWORKVAR();
	CNetworkVar( int, scale );
	CNetworkVector( origin );
	CNetworkVar( int, area );
	CNetworkVarEmbedded( fogparams_t, fog );
};

struct audioparams_t
{
	DECLARE_CLASS_NOBASE( audioparams_t );
	DECLARE_EMBEDDED_NETWORKVAR();
	CNetworkArray( Vector, localSound, NUM_AUDIO_LOCAL_SOUNDS )
	CNetworkVar( int, soundscapeIndex );
	CNetworkVar( int, localBits );
	CNetworkVar( int, entIndex );
};


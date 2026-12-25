#pragma once

#include "gamerules.h"

#define CMultiplayRules C_MultiplayRules

#define MAX_SPEAK_CONCEPT_LEN 64
#define MAX_VOICE_COMMAND_SUBTITLE	256

typedef struct
{
	char m_szSubtitle[MAX_VOICE_COMMAND_SUBTITLE];
	char m_szMenuLabel[MAX_VOICE_COMMAND_SUBTITLE];
} VoiceCommandMenuItem_t;

class CMultiplayRules : public CGameRules
{
public:
	DECLARE_CLASS( CMultiplayRules, CGameRules );

	virtual bool IsMultiplayer( void );

	virtual	bool	Init();

	virtual bool	Damage_IsTimeBased( int iDmgType );			
	virtual bool	Damage_ShouldGibCorpse( int iDmgType );		
	virtual bool	Damage_ShowOnHUD( int iDmgType );				
	virtual bool	Damage_NoPhysicsForce( int iDmgType );		
	virtual bool	Damage_ShouldNotBleed( int iDmgType );			

	virtual int		Damage_GetTimeBased( void );
	virtual int		Damage_GetShouldGibCorpse( void );
	virtual int		Damage_GetShowOnHud( void );
	virtual int		Damage_GetNoPhysicsForce( void );
	virtual int		Damage_GetShouldNotBleed( void );

	CMultiplayRules();
	virtual ~CMultiplayRules();


	virtual bool ShouldDrawHeadLabels();

private:
	CUtlVector< CUtlVector< VoiceCommandMenuItem_t > > m_VoiceCommandMenus;
};

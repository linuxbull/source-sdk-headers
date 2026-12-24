#pragma once
#include "tier0/platform.h"

class CAudioSource;

#pragma pack(push,4)
class CVoiceData
{
public:
	CVoiceData( void );

private:
	float					m_flElapsed;
	CAudioSource 			*m_pAudioSource;
	bool					m_bIgnorePhonemes;
};

class CMouthInfo
{
public:
	byte					mouthopen;
	byte					sndcount;
	int						sndavg;

public:
	CMouthInfo( void );
	virtual ~CMouthInfo( void );

private:
	enum
	{
		MAX_VOICE_DATA = 4
	};

	short					m_nVoiceSources;
	short					m_needsEnvelope;
	CVoiceData				m_VoiceSources[ MAX_VOICE_DATA ];
};
#pragma pack(pop)

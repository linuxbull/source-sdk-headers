#pragma once

enum
{
	CHAN_REPLACE	= -1,
	CHAN_AUTO		= 0,
	CHAN_WEAPON		= 1,
	CHAN_VOICE		= 2,
	CHAN_ITEM		= 3,
	CHAN_BODY		= 4,
	CHAN_STREAM		= 5,		
	CHAN_STATIC		= 6,		
	CHAN_VOICE2		= 7,
	CHAN_VOICE_BASE	= 8,		
	CHAN_USER_BASE	= (CHAN_VOICE_BASE+128)		
};

#define VOL_NORM		1.0f

#define ATTN_NONE		0.0f
#define ATTN_NORM		0.8f
#define ATTN_IDLE		2.0f
#define ATTN_STATIC		1.25f 
#define ATTN_RICOCHET	1.5f

#define ATTN_GUNFIRE	0.27f

enum soundlevel_t
{
	SNDLVL_NONE			= 0,

	SNDLVL_20dB			= 20,			
	SNDLVL_25dB			= 25,			
	SNDLVL_30dB			= 30,			
	SNDLVL_35dB			= 35,
	SNDLVL_40dB			= 40,
	SNDLVL_45dB			= 45,			

	SNDLVL_50dB			= 50,	
	SNDLVL_55dB			= 55,	

	SNDLVL_IDLE			= 60,	
	SNDLVL_60dB			= 60,	

	SNDLVL_65dB			= 65,	
	SNDLVL_STATIC		= 66,	

	SNDLVL_70dB			= 70,	

	SNDLVL_NORM			= 75,
	SNDLVL_75dB			= 75,	

	SNDLVL_80dB			= 80,	
	SNDLVL_TALKING		= 80,	
	SNDLVL_85dB			= 85,	
	SNDLVL_90dB			= 90,	
	SNDLVL_95dB			= 95,
	SNDLVL_100dB		= 100,	
	SNDLVL_105dB		= 105,			
	SNDLVL_110dB		= 110,			
	SNDLVL_120dB		= 120,			
	SNDLVL_130dB		= 130,			

	SNDLVL_GUNFIRE		= 140,	
	SNDLVL_140dB		= 140,	

	SNDLVL_150dB		= 150,	

	SNDLVL_180dB		= 180,			

};

#define MAX_SNDLVL_BITS		9	
#define MIN_SNDLVL_VALUE	0
#define MAX_SNDLVL_VALUE	((1<<MAX_SNDLVL_BITS)-1)

#define ATTN_TO_SNDLVL( a ) (soundlevel_t)(int)((a) ? (50 + 20 / ((float)a)) : 0 )
#define SNDLVL_TO_ATTN( a ) ((a > 50) ? (20.0f / (float)(a - 50)) : 4.0 )

#define MAX_ATTENUATION		3.98f

enum SoundFlags_t
{
	SND_NOFLAGS			= 0,			
	SND_CHANGE_VOL		= (1<<0),		
	SND_CHANGE_PITCH	= (1<<1),		
	SND_STOP			= (1<<2),		
	SND_SPAWNING		= (1<<3),		

	SND_DELAY			= (1<<4),		
	SND_STOP_LOOPING	= (1<<5),		
	SND_SPEAKER			= (1<<6),		

	SND_SHOULDPAUSE		= (1<<7),		
	SND_IGNORE_PHONEMES	= (1<<8),
	SND_IGNORE_NAME		= (1<<9),		

	SND_DO_NOT_OVERWRITE_EXISTING_ON_CHANNEL = (1<<10),
};

#define SND_FLAG_BITS_ENCODE 11

#define MAX_SOUND_INDEX_BITS	14
#define	MAX_SOUNDS				(1<<MAX_SOUND_INDEX_BITS)

#if !defined( IN_XBOX_CODELINE )

#define MAX_SOUND_DELAY_MSEC_ENCODE_BITS	(13)
#else

#define MAX_SOUND_DELAY_MSEC_ENCODE_BITS	(17)
#endif

#define MAX_SOUND_DELAY_MSEC				(1<<(MAX_SOUND_DELAY_MSEC_ENCODE_BITS-1))    

#define	PITCH_NORM		100			
#define PITCH_LOW		95			
#define PITCH_HIGH		120

#define DEFAULT_SOUND_PACKET_VOLUME 1.0f
#define DEFAULT_SOUND_PACKET_PITCH	100
#define DEFAULT_SOUND_PACKET_DELAY	0.0f

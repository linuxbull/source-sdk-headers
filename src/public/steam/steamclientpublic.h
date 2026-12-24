#pragma once
#include "tier0/platform.h"

enum EUniverse : int;

#pragma pack( push, 1 )
class CSteamID
{
public:
	uint64 ConvertToUint64() const { return m_steamid.m_unAll64Bits; }

private:
	union SteamID_t
	{
		struct SteamIDComponent_t
		{
			uint32				m_unAccountID : 32;
			unsigned int		m_unAccountInstance : 20;
			unsigned int		m_EAccountType : 4;
			EUniverse			m_EUniverse : 8;
		} m_comp;

		uint64 m_unAll64Bits;
	} m_steamid;
};
#pragma pack( pop )

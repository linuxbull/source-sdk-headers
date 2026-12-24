#pragma once
#include "const.h"
#include "tier0/platform.h"

class IHandleEntity;

enum INVALID_EHANDLE_tag
{
	INVALID_EHANDLE
};

class CBaseHandle
{
	friend class CBaseEntityList;

public:
	CBaseHandle()							{ m_Index = INVALID_EHANDLE_INDEX; }
	CBaseHandle( INVALID_EHANDLE_tag )		{ m_Index = INVALID_EHANDLE_INDEX; }
	CBaseHandle( const CBaseHandle &other )	{ m_Index = other.m_Index; }
	CBaseHandle( int iEntry, int iSerialNumber ) { Init( iEntry, iSerialNumber ); }

	void Init( int iEntry, int iSerialNumber )	{ m_Index = iEntry | (iSerialNumber << NUM_SERIAL_NUM_SHIFT_BITS); }
	void Term()									{ m_Index = INVALID_EHANDLE_INDEX; }
	bool IsValid() const						{ return m_Index != INVALID_EHANDLE_INDEX; }
	int GetEntryIndex() const
	{
		if ( !IsValid() )
			return NUM_ENT_ENTRIES-1;
		return m_Index & ENT_ENTRY_MASK;
	}
	int GetSerialNumber() const					{ return m_Index >> NUM_SERIAL_NUM_SHIFT_BITS; }
	int ToInt() const							{ return (int)m_Index; }
	bool operator !=( const CBaseHandle &other ) const	{ return m_Index != other.m_Index; }
	bool operator ==( const CBaseHandle &other ) const	{ return m_Index == other.m_Index; }
	bool operator <( const CBaseHandle &other ) const	{ return m_Index < other.m_Index; }

protected:
	uint32	m_Index;
};

#include "ihandleentity.h"

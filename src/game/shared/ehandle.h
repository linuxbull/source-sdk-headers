#pragma once
#include "basehandle.h"

template< class T >
class CHandle : public CBaseHandle
{
public:
	CHandle() {}
	CHandle( INVALID_EHANDLE_tag ) : CBaseHandle( INVALID_EHANDLE ) {}
	CHandle( int iEntry, int iSerialNumber ) { Init( iEntry, iSerialNumber ); }
};
// Get(), Set() and operator-> need the game's entity list and are omitted.

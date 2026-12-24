#pragma once
#include <stddef.h>

#ifndef NO_STRING_T
#ifdef WEAK_STRING_T
typedef int string_t;
#else
struct string_t
{
public:
	bool operator!() const							{ return ( pszValue == NULL ); }
	bool operator==( const string_t &rhs ) const	{ return ( pszValue == rhs.pszValue ); }
	bool operator!=( const string_t &rhs ) const	{ return ( pszValue != rhs.pszValue ); }
	const char *ToCStr() const						{ return ( pszValue ) ? pszValue : ""; }

protected:
	const char *pszValue;
};
#endif
#else
typedef const char *string_t;
#endif

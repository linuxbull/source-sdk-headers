#pragma once

class IRefCounted
{
public:
	virtual int AddRef() = 0;
	virtual int Release() = 0;
};

template< class T >
class CBaseAutoPtr
{
public:
	CBaseAutoPtr() : m_pObject( 0 ) {}
	CBaseAutoPtr( T *pFrom ) : m_pObject( pFrom ) {}

	operator T *()						{ return m_pObject; }
	T *operator->()						{ return m_pObject; }
	T *operator=( T *p )				{ m_pObject = p; return p; }
	bool operator!() const				{ return !m_pObject; }
	T *GetPtr() const					{ return m_pObject; }

protected:
	T *m_pObject;
};

template< class T >
class CRefPtr : public CBaseAutoPtr< T >
{
	typedef CBaseAutoPtr< T > BaseClass;
public:
	CRefPtr() {}
	CRefPtr( T *pInit ) : BaseClass( pInit ) {}
	~CRefPtr()							{ if ( BaseClass::m_pObject ) BaseClass::m_pObject->Release(); }

	void operator=( const CRefPtr &from )	{ SetAddRef( from.m_pObject ); }
	T *operator=( T *p )				{ return BaseClass::operator=( p ); }

	void SetAddRef( T *pFrom )			{ if ( pFrom ) pFrom->AddRef(); SafeRelease(); BaseClass::m_pObject = pFrom; }
	void AssignAddRef( T *pFrom )		{ SetAddRef( pFrom ); }
	void SafeRelease()					{ if ( BaseClass::m_pObject ) BaseClass::m_pObject->Release(); BaseClass::m_pObject = 0; }
};

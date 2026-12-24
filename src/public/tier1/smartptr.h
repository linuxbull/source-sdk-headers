#pragma once

template< class T >
class CSmartPtr
{
public:
	CSmartPtr();
	~CSmartPtr();
	T *GetObject() const { return m_pObj; }

private:
	T *m_pObj;
};

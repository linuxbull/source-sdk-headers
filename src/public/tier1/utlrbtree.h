#pragma once
#include "tier1/utlmemory.h"

template< class T, class I >
struct UtlRBTreeNode_t;

template< class T, class I = unsigned short, typename L = bool (*)( const T &, const T & ), class M = CUtlMemory< UtlRBTreeNode_t< T, I >, I > >
class CUtlRBTree
{
public:
	int Count() const { return m_NumElements; }

protected:
	typedef L LessFunc_t;
	typedef UtlRBTreeNode_t< T, I > Node_t;

	LessFunc_t m_LessFunc;
	M m_Elements;
	I m_Root;
	I m_NumElements;
	I m_FirstFree;
	typename M::Iterator_t m_LastAlloc;
	Node_t* m_pElements;
};

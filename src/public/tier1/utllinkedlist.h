#pragma once
#include "tier1/utlmemory.h"

template< class T, class S >
struct UtlLinkedListElem_t;

template< class T, class S = unsigned short, class M = CUtlMemory< UtlLinkedListElem_t<T, S>, S > >
class CUtlLinkedList
{
public:
	int Count() const { return m_ElementCount; }

protected:
	typedef UtlLinkedListElem_t<T, S>  ListElem_t;

	M	m_Memory;
	S	m_Head;
	S	m_Tail;
	S	m_FirstFree;
	S	m_ElementCount;
	S	m_NumAlloced;
	typename M::Iterator_t	m_LastAlloc;
	ListElem_t  *m_pElements;
};

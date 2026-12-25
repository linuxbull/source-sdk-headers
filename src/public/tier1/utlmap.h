#pragma once
#include "tier1/utlrbtree.h"

struct base_utlmap_t
{
};

template< typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)( const K &, const K & ) >
class CUtlMap : public base_utlmap_t
{
public:
	struct Node_t
	{
		K key;
		T elem;
	};

	class CKeyLess
	{
	public:
		LessFunc_t m_LessFunc;
	};

	typedef CUtlRBTree< Node_t, I, CKeyLess > CTree;

	unsigned int Count() const { return m_Tree.Count(); }

protected:
	CTree m_Tree;
};

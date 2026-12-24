#pragma once

struct model_t;

typedef unsigned short MDLHandle_t;

class IModelLoadCallback
{
public:
	virtual void OnModelLoadComplete( const model_t* pModel ) = 0;
protected:
	~IModelLoadCallback();
};

class CRefCountedModelIndex
{
public:
	CRefCountedModelIndex();
	~CRefCountedModelIndex();
	CRefCountedModelIndex( const CRefCountedModelIndex& src );
	int Get() const { return m_nIndex; }

private:
	int m_nIndex;
};

#pragma once

class IMaterial;

class CMaterialReference
{
public:
	CMaterialReference( char const* pMaterialName = 0, const char *pTextureGroupName = 0, bool bComplain = true );
	~CMaterialReference();
	bool IsValid() { return m_pMaterial != 0; }
	operator IMaterial*() const { return m_pMaterial; }

private:
	IMaterial* m_pMaterial;
};

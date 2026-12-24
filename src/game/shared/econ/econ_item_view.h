#pragma once
#include "datamap.h"
#include "networkvar.h"
#include "tier1/utlvector.h"

class CEconItemAttribute;
class CAttributeManager;

class CAttributeList
{
	DECLARE_CLASS_NOBASE( CAttributeList );
public:
	DECLARE_EMBEDDED_NETWORKVAR();
	DECLARE_DATADESC();

	CAttributeList();

private:
	CUtlVector<CEconItemAttribute>		m_Attributes;
	CAttributeManager		*m_pManager;
};

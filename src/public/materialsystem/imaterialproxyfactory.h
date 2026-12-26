#pragma once

#include "tier0/platform.h"
#include "tier0/basetypes.h"
#include "tier1/interface.h"

#define IMATERIAL_PROXY_FACTOR_INTERFACE_VERSION "IMaterialProxyFactory001"

class IMaterialProxy;

abstract_class IMaterialProxyFactory
{
public:
	virtual IMaterialProxy *CreateProxy( const char *proxyName ) = 0;
	virtual void DeleteProxy( IMaterialProxy *pProxy ) = 0;
};

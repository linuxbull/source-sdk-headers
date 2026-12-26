#pragma once

typedef void* (*CreateInterfaceFn)(const char *pName, int *pReturnCode);

class IBaseInterface
{
public:
	virtual ~IBaseInterface() {}
};

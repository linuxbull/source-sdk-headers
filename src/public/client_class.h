#pragma once

class ClientClass;
class RecvTable;

#define DECLARE_CLIENTCLASS_NOBASE()
#define DECLARE_NETWORKCLASS() DECLARE_CLIENTCLASS()
#define DECLARE_CLIENTCLASS() \
	virtual int YouForgotToImplementOrDeclareClientClass(); \
	virtual ClientClass* GetClientClass();

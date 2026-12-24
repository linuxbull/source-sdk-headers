#pragma once

class ClientClass;
class RecvTable;

#define DECLARE_CLIENTCLASS() \
	virtual int YouForgotToImplementOrDeclareClientClass(); \
	virtual ClientClass* GetClientClass();

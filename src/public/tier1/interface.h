#pragma once

#if !defined(_X360)
#define CREATEINTERFACE_PROCNAME "CreateInterface"
#else
// x360 only allows ordinal exports, .def files export "CreateInterface" at 1
#define CREATEINTERFACE_PROCNAME ((const char *)1)
#endif

typedef void *(*CreateInterfaceFn)(const char *pName, int *pReturnCode);
typedef void *(*InstantiateInterfaceFn)();

// Used internally to register classes.
class InterfaceReg {
public:
  InterfaceReg(InstantiateInterfaceFn fn, const char *pName);

public:
  InstantiateInterfaceFn m_CreateFn;
  const char *m_pName;

  InterfaceReg *m_pNext; // For the global list.
  // static InterfaceReg *s_pInterfaceRegs;
};

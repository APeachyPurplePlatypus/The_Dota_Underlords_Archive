#pragma once
// src: str "VScriptManager010"; public SDK public/vscript/ivscript.h IScriptManager (CreateVM, DestroyVM), after IAppSystem.
#include "iapp_system.h"

class IScriptVM;

// guess: class and method names, no RTTI in the game modules
class IScriptDebugger {
public:
    virtual bool Connect(const char* pszVMName) = 0;     // slot 0: client.dll:0x2ccc06
    virtual void v01() = 0;
    virtual void AttachToVM(void* pInternalVM) = 0;       // slot 2 (+0x10): client.dll:0x2ccc28
};

class IScriptManager : public IAppSystem {
public:
    virtual IScriptVM* CreateVM(int nLanguage) = 0;      // slot 11, public SDK name
    virtual void DestroyVM(IScriptVM* pVM) = 0;          // slot 12, public SDK name
    virtual IScriptDebugger* GetDebugger() = 0;          // slot 13 (+0x68): client.dll:0x2ccbf3 guess: name
};

extern IScriptManager* scriptmanager; // src: client.dll:0x111bd80, public SDK name (g_pScriptManager is client.dll:0x1184010)

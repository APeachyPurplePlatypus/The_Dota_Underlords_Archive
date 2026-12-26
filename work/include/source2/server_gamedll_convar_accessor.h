#pragma once
// src: RTTI (.?AVCGameDLL_ConVarAccessor@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x846290 (218 B).
// Standalone Source 2 server CGameDLL_ConVarAccessor header.

#include <stddef.h>
#include <stdint.h>

class IConVarCallbackLink {
public:
    virtual void Cb0();
    virtual void Cb1();
    virtual void Cb2();
    virtual void InstallCallback(void* pCallback); // slot 3 (+0x18)
};

class CGameDLLConCommandBase {
public:
    virtual void Cc0();
    virtual bool IsCommand() const;                // slot 1 (+0x08)
    virtual void Cc2();
    virtual bool IsFlagSet(int32_t nFlag) const;   // slot 3 (+0x18)
    virtual void Cc4();
    virtual void Cc5();
    virtual void Cc6();
    virtual const char* GetName() const;           // slot 7 (+0x38)

    CGameDLLConCommandBase* m_pNext;               // +0x08
    bool m_bRegistered;                            // +0x10
    bool m_bIsInternal;                            // +0x11
    const char* m_pszName;                         // +0x18
    const char* m_pszHelpString;                   // +0x20
    uint64_t m_nFlags;                             // +0x28
    IConVarCallbackLink m_CallbackLink;            // +0x30
};
static_assert(offsetof(CGameDLLConCommandBase, m_CallbackLink) == 0x30, "CGameDLLConCommandBase::m_CallbackLink");

class ConVar;
typedef void (*FnChangeCallback_t)(ConVar* pConVar, const char* pszOldString, float flOldValue); // public SDK

class ICVarServerAccessor {
public:
    virtual void Cv00(); virtual void Cv01(); virtual void Cv02(); virtual void Cv03();
    virtual void Cv04(); virtual void Cv05(); virtual void Cv06(); virtual void Cv07();
    virtual void Cv08(); virtual void Cv09(); virtual void Cv10(); virtual void Cv11();
    virtual void RegisterConCommand(CGameDLLConCommandBase* pCmd);    // slot 12 (+0x60)
    virtual void Cv13();
    virtual void Cv14();
    virtual void* FindRegisteredCallback(const char* pszName);        // slot 15 (+0x78)
    virtual void Cv16(); virtual void Cv17(); virtual void Cv18();
    virtual ConVar* FindVar(const char* pszName);                     // slot 19 (+0x98) src: public SDK ICvar::FindVar; server.dll:0x3d62b0
    virtual void Cv20(); virtual void Cv21();
    virtual void InstallGlobalChangeCallback(FnChangeCallback_t callback); // slot 22 (+0xb0) src: public SDK ICvar; server.dll:0x80ca9a
    virtual void RemoveGlobalChangeCallback(FnChangeCallback_t callback);  // slot 23 (+0xb8) src: public SDK ICvar; server.dll:0x80ca1a
};

extern ICVarServerAccessor* g_pCVarServerAccessor;                     // src: server.dll:0x1254248
void* Server_GetDefaultConVarCallback(CGameDLLConCommandBase* pCmd);   // src: server.dll:0xbdbb00

// ---- CGameDLL_ConVarAccessor (server.dll:0x846290) ----
class CGameDLL_ConVarAccessor {
public:
    virtual bool RegisterConCommandBase(CGameDLLConCommandBase* pVar); // server.dll:0x846290 (218 B)
};
extern CGameDLL_ConVarAccessor g_ConVarAccessor; // src: public SDK name; server.dll:0x11a68f8 (its vtable is RTTI CGameDLL_ConVarAccessor)

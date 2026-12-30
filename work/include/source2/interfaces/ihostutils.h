#pragma once
// src: str "HostUtils001"; RTTI .?AVCHostUtils@@ in host.dll (vtable 0x33dea0: the slots of IAppSystem, then the ten below).
//      Names: the recorded methods of CHostUtils (host_systems.h).
#include "iapp_system.h"

class IHostUtils : public IAppSystem {
public:
    virtual uint8_t GetActorGender(const char* pszModel) = 0;             // slot 11 (+0x58), host.dll:0x1e6af0
    virtual uint16_t MapGenderToToken(uint8_t nGender) = 0;               // slot 12 (+0x60), host.dll:0x1e6be0
    virtual uint16_t GetActorGenderSymbol(const char* pszModel) = 0;      // slot 13 (+0x68), host.dll:0x1e6c00
    virtual const char* GetActorGenderString(const char* pszModel) = 0;   // slot 14 (+0x70), host.dll:0x1e6d00
    virtual void HostUtilsSlot15() = 0;
    virtual void FixupGenderedStringForActor(const char* pszModel, const char* pszIn, char* pszOut, int nOutLen) = 0; // slot 16 (+0x80), host.dll:0x1e67d0
    virtual void FixupGenderedString(uint8_t eGender, const char* pszIn, char* pszOut, int nOutLen) = 0;              // slot 17 (+0x88), host.dll:0x1e6690
    virtual void* GetSharedSymbolTable() = 0;                                                                  // slot 18 (+0x90); src: guess - server.dll:0x84a0ae -> 0x12bdab8
    virtual void UpdateFootstepSurfaceProperties(class ISurfacePropertiesMgrHost* pMgr) = 0; // slot 19 (+0x98), host.dll:0x1e6f00
    virtual void* GetFootstepSurfaceData(const char* pszName) = 0;                           // slot 20 (+0xa0), host.dll:0x1e71b0
};

extern IHostUtils* g_pHostUtils; // src: server.dll:0x1253d78

#pragma once
// src: RTTI (.?AVCSchemaRegistration_server@@ in server.dll, COL off=0x0);
//      str ("server.dll", "server");
//      disasm server.dll:0xa73ac0 (272 B).
// Standalone Source 2 server CSchemaRegistration_server header.

#include <stddef.h>
#include <stdint.h>

class IServerSchemaSystem {
public:
    virtual void Ss00(); virtual void Ss01(); virtual void Ss02(); virtual void Ss03();
    virtual void Ss04(); virtual void Ss05(); virtual void Ss06(); virtual void Ss07();
    virtual void Ss08(); virtual void Ss09(); virtual void Ss10(); virtual void Ss11();
    virtual void Ss12(); virtual void Ss13(); virtual void Ss14(); virtual void Ss15();
    virtual void Ss16(); virtual void Ss17(); virtual void Ss18(); virtual void Ss19();
    virtual void Ss20(); virtual void Ss21(); virtual void Ss22(); virtual void Ss23();
    virtual void Ss24(); virtual void Ss25(); virtual void Ss26(); virtual void Ss27();
    virtual void Ss28(); virtual void Ss29(); virtual void Ss30(); virtual void Ss31();
    virtual void RegisterClasses(const char* pszDll, const char* pszMod, void* pCookie, uint32_t nVer, const void* pList); // slot 32 (+0x100)
    virtual void RegisterEnums(const char* pszDll, const char* pszMod, void* pCookie, uint32_t nVer, const void* pList);   // slot 33 (+0x108)
    virtual bool InstallBindings(const char* pszDll, const char* pszMod, void* pCookie, uint32_t nVer, const void* pBindings, void* pCtx); // slot 34 (+0x110)
    virtual void PostInstallBindings(const void* pBindings); // slot 35 (+0x118)
};

extern int32_t g_nServerSchemaRegPass;       // src: server.dll:0x12be3b0
extern uint64_t g_ServerSchemaRegCookie;     // src: server.dll:0x126e910
extern const uint64_t g_ServerSchemaClasses; // src: server.dll:0xfb5d40
extern const uint64_t g_ServerSchemaEnums;   // src: server.dll:0xfb3ce0
extern const uint64_t g_ServerSchemaBindings;// src: server.dll:0xfb40b0

// ---- CSchemaRegistration_server (server.dll:0xa73ac0) ----
class CSchemaRegistration_server {
public:
    virtual ~CSchemaRegistration_server();
    void InitRegistration(); // src: server.dll:0xa71d40
    bool RegisterSchema(IServerSchemaSystem* pSchemaSystem, int32_t nPass, void* pContext); // server.dll:0xa73ac0 (272 B)
};

#pragma once
// src: RTTI (.?AVCSchemaRegistration_client@@ in client.dll:0x97dba0)
//      str "client.dll" @ 0xea8f90, "client" @ 0xd78a60
// Canonical Source 2 CSchemaRegistration_client header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

class IClientSchemaSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void RegisterClasses(const char* pszDll, const char* pszScope, void* pScopeData, uint32_t nFlags, const void* pClassTable);           // slot 32 (+0x100)
    virtual void RegisterEnums(const char* pszDll, const char* pszScope, void* pScopeData, uint32_t nFlags, const void* pEnumTable);              // slot 33 (+0x108)
    virtual bool RegisterBindings(const char* pszDll, const char* pszScope, void* pScopeData, uint32_t nFlags, const void* pBindingTable, void* pCtx); // slot 34 (+0x110)
    virtual void PostRegisterBindings(const void* pBindingTable);                                                                                 // slot 35 (+0x118)
};

extern int32_t g_nClientSchemaRegistrationCount; // src: client.dll:0x11904b8
extern uint8_t g_ClientSchemaScopeData;          // src: client.dll:0x11435f0
extern const uint8_t g_ClientSchemaClassTable;   // src: client.dll:0xecb0b0
extern const uint8_t g_ClientSchemaEnumTable;    // src: client.dll:0xeca320
extern const uint8_t g_ClientSchemaBindingTable; // src: client.dll:0xeca5b0

class CSchemaRegistration_client {
public:
    void InitTypes(); // src: client.dll:0x97bc00

    bool RegisterStage(IClientSchemaSystem* pSchemaSystem, int32_t nStage, void* pCtx); // src: client.dll:0x97dba0
};

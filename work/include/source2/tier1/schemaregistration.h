#pragma once
// src: tier1/schemaregistration.cpp (`"SchemaSystem_001"` @ host.dll:0x2e27f8,
//      host.dll:0x2a7b10, 0x2a7b50, 0x2a7e10, 0x2a7e60 — 3-DLL shared across host, server, client)
// Reconstructed Source 2 header: tier1/schemaregistration.h.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class ISchemaSystem;

struct SchemaSystemTypeRegistration_t {
    const char* m_pszName;    // +0x00
    const char* m_pszModule;  // +0x08
    void* m_pFactory;         // +0x10
    void* m_pTypeScope;       // +0x18
    uint32_t m_nFlags;        // +0x20
    bool m_bRegistered;       // +0x24
    bool m_bUnregistered;     // +0x25
};
static_assert(offsetof(SchemaSystemTypeRegistration_t, m_bRegistered) == 0x24, "m_bRegistered offset");
static_assert(offsetof(SchemaSystemTypeRegistration_t, m_bUnregistered) == 0x25, "m_bUnregistered offset");

struct SchemaRegistrationNode_t {
    SchemaRegistrationNode_t* m_pNext;      // +0x00
    SchemaSystemTypeRegistration_t* m_pReg; // +0x08
};

struct SchemaModuleDescriptor_t {
    const char* m_pszModuleName;
    void* m_pBindings;
    void* m_pTypeScopes;
    void* m_pMetadata;
    uint64_t m_nVersion;
};
static_assert(sizeof(SchemaModuleDescriptor_t) == 0x28, "SchemaModuleDescriptor_t size");

class ISchemaSystemRegistry {
public:
    virtual void RegisterModule(SchemaModuleDescriptor_t* pModuleDesc) = 0;   // +0x00 (slot 0)
    virtual void UnregisterModule(SchemaModuleDescriptor_t* pModuleDesc) = 0; // +0x08 (slot 1)
    virtual void RegisterType(SchemaSystemTypeRegistration_t* pReg) = 0;      // +0x10 (slot 2)
    virtual void UnregisterType(SchemaSystemTypeRegistration_t* pReg) = 0;    // +0x18 (slot 3, host.dll:0x2a7f48)
};

extern ISchemaSystemRegistry* g_pSchemaRegistry;    // src: host.dll:0x3a7db0
extern ISchemaSystem* g_pSchemaSystem;              // src: host.dll:0x3a7d90
extern SchemaModuleDescriptor_t g_SchemaModuleDesc; // src: host.dll:0x3a92c0
extern bool g_bSchemaModuleRegistered;              // src: host.dll:0x3a92e8
extern int g_nSchemaConnectRefCount;                // src: host.dll:0x3a92ec
extern bool g_bSchemaSystemConnected;               // src: host.dll:0x3a92fc
extern SchemaRegistrationNode_t* g_pSchemaRegHead;  // src: host.dll:0x3a9308

void ConnectSchemaModule();                                                            // src: host.dll:0x2a7b10
void DisconnectSchemaModule();                                                         // src: host.dll:0x2a7b50
bool ReconnectSchemaSystemInterface(const char* pInterfaceName, ISchemaSystem* pIface);// src: host.dll:0x2a7e10
void RegisterPendingSchemaTypes();                                                     // src: host.dll:0x2a7e60
void UnregisterPendingSchemaTypes();                                                   // src: host.dll:0x2a7eb0
void UnregisterSchemaTypes(SchemaSystemTypeRegistration_t** ppRegs, int nCount);       // src: host.dll:0x2a7f10, client.dll:0xc22a80, server.dll:0xbfe480
void ConnectSchemaSystemInternal(ISchemaSystem* pSchema);                              // src: host.dll:0x2a7be0

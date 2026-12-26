// src: tier1/schemaregistration.cpp (`"SchemaSystem_001"` @ host.dll:0x2e27f8,
//      host.dll:0x2a7b50, 0x2a7e10, 0x2a7e60 — 3-DLL shared across host, server, client)
// Reconstructed Source 2 Translation Unit: tier1/schemaregistration.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/schemaregistration.h"

void DisconnectSchemaModule() { // src: host.dll:0x2a7b50 (69B x3)
    if (--g_nSchemaConnectRefCount == 0 && g_pSchemaRegistry) {
        UnregisterPendingSchemaTypes();
        if (g_bSchemaModuleRegistered) {
            g_pSchemaRegistry->UnregisterModule(&g_SchemaModuleDesc);
            g_bSchemaModuleRegistered = false;
        }
    }
}

bool ReconnectSchemaSystemInterface(const char* pInterfaceName, ISchemaSystem* pInterface) { // src: host.dll:0x2a7e10 (75B x3)
    if (strcmp("SchemaSystem_001", pInterfaceName) != 0) {
        return false;
    }
    if (!g_bSchemaSystemConnected) {
        g_pSchemaSystem = pInterface;
        ConnectSchemaSystemInternal(pInterface);
        g_bSchemaSystemConnected = true;
    }
    return true;
}

void RegisterPendingSchemaTypes() { // src: host.dll:0x2a7e60 (69B x3)
    for (SchemaRegistrationNode_t* pNode = g_pSchemaRegHead; pNode; pNode = pNode->m_pNext) {
        if (!pNode->m_pReg->m_bRegistered && !pNode->m_pReg->m_bUnregistered) {
            pNode->m_pReg->m_bRegistered = true;
            g_pSchemaRegistry->RegisterType(pNode->m_pReg);
        }
    }
}

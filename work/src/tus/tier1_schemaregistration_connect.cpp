// src: tier1/schemaregistration.cpp (host.dll:0x2a7b10 — 3-DLL shared across host, server, client)
// Reconstructed Source 2 Translation Unit: tier1/schemaregistration.cpp (ConnectSchemaModule)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/schemaregistration.h"

void ConnectSchemaModule() { // src: host.dll:0x2a7b10 (60B x3)
    if (g_pSchemaRegistry) {
        if (!g_bSchemaModuleRegistered) {
            g_pSchemaRegistry->RegisterModule(&g_SchemaModuleDesc);
            g_bSchemaModuleRegistered = true;
        }
        RegisterPendingSchemaTypes();
    }
    ++g_nSchemaConnectRefCount;
}

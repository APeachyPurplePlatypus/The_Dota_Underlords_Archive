// src: RTTI (.?AVCSchemaRegistration_client@@ in client.dll:0x97dba0)
// Reconstructed CSchemaRegistration_client::RegisterStage.

#include "../../include/source2/client_schema_registration.h"

bool CSchemaRegistration_client::RegisterStage(IClientSchemaSystem* pSchemaSystem, int32_t nStage, void* pCtx) {
    if (nStage == 0) {
        InitTypes();
        ++g_nClientSchemaRegistrationCount;
        return true;
    }
    if (nStage == 1) {
        pSchemaSystem->RegisterClasses("client.dll", "client", &g_ClientSchemaScopeData, 0xcd, &g_ClientSchemaClassTable);
        pSchemaSystem->RegisterEnums("client.dll", "client", &g_ClientSchemaScopeData, 0xcd, &g_ClientSchemaEnumTable);
        ++g_nClientSchemaRegistrationCount;
        return true;
    }
    if (nStage == 2) {
        if (!pSchemaSystem->RegisterBindings("client.dll", "client", &g_ClientSchemaScopeData, 0xcd, &g_ClientSchemaBindingTable, pCtx)) {
            return false;
        }
    } else if (nStage == 3) {
        pSchemaSystem->PostRegisterBindings(&g_ClientSchemaBindingTable);
    }
    ++g_nClientSchemaRegistrationCount;
    return true;
}

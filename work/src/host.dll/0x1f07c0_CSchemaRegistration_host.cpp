// src: host/schema_registration_host.cpp (`host.dll:0x1f07c0`, 272B — CSchemaRegistration_host)
// Reconstructed Source 2 Translation Unit: host/schema_registration_host.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/host_systems.h"

bool CSchemaRegistration_host::ProcessRegistrationPhase(ISchemaSystemHost* pSchemaSystem, int nPhase, void* pExtra) { // src: host.dll:0x1f07c0 (272B)
    if (nPhase == 0) {
        InitHostSchemaDescriptors();
        ++g_nHostSchemaRegistrationPhase;
        return true;
    }
    if (nPhase == 1) {
        pSchemaSystem->RegisterTypeScopeA("host.dll", "host", &g_HostSchemaModuleDesc, 0x22, &g_HostSchemaTypeInfoA);
        pSchemaSystem->RegisterTypeScopeB("host.dll", "host", &g_HostSchemaModuleDesc, 0x22, &g_HostSchemaTypeInfoB);
        ++g_nHostSchemaRegistrationPhase;
        return true;
    }
    if (nPhase == 2) {
        if (!pSchemaSystem->RegisterClassBindings("host.dll", "host", &g_HostSchemaModuleDesc, 0x22, &g_HostSchemaClassInfo, pExtra)) {
            return false;
        }
    } else if (nPhase == 3) {
        pSchemaSystem->FinishRegistration(&g_HostSchemaClassInfo);
    }
    ++g_nHostSchemaRegistrationPhase;
    return true;
}

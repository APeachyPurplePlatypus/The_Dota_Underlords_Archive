// src: RTTI .?AVCSource2ServerSerializers@@ (vtable server.dll:0xef2b90 slot 3, IAppSystem::Init);
//      str "ConfigurationSystem_001" (g_pConfigurationSystem, server.dll:0x12542d0),
//      "CGlobalConfigValueRegistry::HookUpConfigValue" (server.dll:0xbf7f90),
//      ConVar_Register (server.dll:0xbdb5d0).
#include "source2/server_serializers.h"
#include "source2/server_gamedll_convar_accessor.h"

extern ServerSerializerEntry_t* g_pServerSerializerList; // src: server.dll:0x12b3838; guess: name
extern void* g_pConfigurationSystem;                     // src: str "ConfigurationSystem_001"; server.dll:0x12542d0

void HookUpConfigValues();                                                    // src: str "CGlobalConfigValueRegistry::HookUpConfigValue"; server.dll:0xbf7f90
void ConVar_Register(uint64_t nCVarFlag, CGameDLL_ConVarAccessor* pAccessor); // src: public SDK name; server.dll:0xbdb5d0

// server.dll:0x748cb0 (309 B)
int CSource2ServerSerializers::Init() {
    if (InitSerializers()) {
        for (ServerSerializerEntry_t* pEntry = g_pServerSerializerList; pEntry != nullptr; pEntry = pEntry->m_pNext) {
            m_vecSerializers.AddToTail(pEntry);
        }

        if (g_pConfigurationSystem) {
            HookUpConfigValues();
        }

        if (g_pCVarServerAccessor) {
            ConVar_Register(0, nullptr);
        }

        return 1;
    }

    return 0;
}

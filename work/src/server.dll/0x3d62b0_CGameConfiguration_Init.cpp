// src: RTTI .?AVCGameConfiguration@@ (vtable server.dll:0xe26d08 slot 3; called by CGameConfigurationDAC::Init 0x1a2dd0);
//      str "-tickrate", "developer". The client form is work/src/client.dll/0x2923e0_CGameConfiguration.cpp.
#include "source2/game_configuration.h"
#include "source2/server_gamedll_convar_accessor.h"

extern ConVar* developer;            // src: str "developer" (server.dll:0x12b5fa8 keeps the convar found under that name)
extern void* g_pConfigurationSystem; // src: str "ConfigurationSystem_001"; server.dll:0x12542d0

void MathLib_Init();                                                            // src: server.dll:0xb8be00
void ConVar_Register(uint64_t nCVarFlag, CGameDLL_ConVarAccessor* pAccessor);   // src: public SDK name; server.dll:0xbdb5d0
void HookUpConfigValues();                                                      // src: str "CGlobalConfigValueRegistry::HookUpConfigValue"; server.dll:0xbf7f90

const uint64_t FCVAR_GAMEDLL = 1 << 2; // src: public SDK tier1/iconvar.h

int32_t CGameConfiguration::Init() {
    MathLib_Init();

    m_flTickInterval = -1.0f;
    if (CommandLine()->FindParm("-tickrate")) {
        float flTickRate = static_cast<float>(CommandLine()->ParmValue("-tickrate", 0));
        if (flTickRate > 10.0f) {
            m_flTickInterval = 1.0f / flTickRate;
        }
    }

    ConVar_Register(FCVAR_GAMEDLL, &g_ConVarAccessor);
    developer = g_pCVarServerAccessor->FindVar("developer");
    if (g_pConfigurationSystem) {
        HookUpConfigValues();
    }
    if (g_pCVarServerAccessor) {
        ConVar_Register(0, nullptr);
    }
    return 1;
}

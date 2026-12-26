// src: RTTI (.?AVCGameConfigurationDAC@@ in client.dll & server.dll;
//      str "player" @ 0xd6dca4, str "worldent" @ 0xd6dc98, str "soundent" @ 0xd6dcc0,
//      str "player_manager" @ 0xd6dcb0, str "-dac_use_mobile_renderer" @ 0xe3cf88,
//      str "func_brush" @ 0xe5e250, str "DACClientCore" @ 0xe365b0;
//      imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!CommandLine)
// Reconstructed Source 2 CGameConfigurationDAC methods (3 RVAs in client.dll):
//   GetRendererToken (0x6998f0, 63 B), PostInitClientCore (0x699880, 99 B),
//   IsSpecialEntityClass (0x2931b0, 105 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/tier0_commandline.h"
#include "../../include/source2/game_config_dac.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

struct CEntityClassFactory;
struct CGameConfigHelpers {
    static bool BasePostInit();                                                                         // src: client.dll:0x292f90
    static void BindClientGlobals(void* pEntitySystem, void* pGlobalVars);                              // src: client.dll:0xa5c280
    static void RegisterClientSystems();                                                                // src: client.dll:0x847c90
    static void FindEntityClass(void* pEntitySystem, CEntityClassFactory** ppOut, const char* pszName); // src: client.dll:0xa4df50
    static void RegisterClientCoreModule(const char* pszModuleName);                                    // src: client.dll:0x294210
};

extern void* g_pConfigEntitySystem;              // src: client.dll:0x111b040
extern void* g_pConfigGlobalVars;                // src: client.dll:0x105fa28
extern CEntityClassFactory* g_pFuncBrushClass;   // src: client.dll:0x1156538

// client.dll:0x6998f0 (63 B), server.dll:0x1a3260 (63 B)
RendererToken_t CGameConfigurationDAC::GetRendererToken() {
    RendererToken_t token;
    if (CommandLine()->HasParm("-dac_use_mobile_renderer")) {
        token.m_nHash = 0x2349b5d9u;
        return token;
    }
    token.m_nHash = 0xa022dad9u;
    return token;
}

// client.dll:0x699880 (99 B)
bool CGameConfigurationDAC::PostInitClientCore(void* pUnused) {
    (void)pUnused;
    if (CGameConfigHelpers::BasePostInit()) {
        CGameConfigHelpers::BindClientGlobals(g_pConfigEntitySystem, g_pConfigGlobalVars);
        CGameConfigHelpers::RegisterClientSystems();
        CEntityClassFactory* pBrush;
        CGameConfigHelpers::FindEntityClass(g_pConfigEntitySystem, &pBrush, "func_brush");
        g_pFuncBrushClass = pBrush;
        CGameConfigHelpers::RegisterClientCoreModule("DACClientCore");
        return true;
    }
    return false;
}

// client.dll:0x2931b0 (105 B), server.dll:0x3d70d0 (105 B)
bool CGameConfigurationDAC::IsSpecialEntityClass(const char* pszClassName) {
    if (V_stricmp_fast(pszClassName, "player") == 0 ||
        V_stricmp_fast(pszClassName, "worldent") == 0 ||
        V_stricmp_fast(pszClassName, "soundent") == 0 ||
        V_stricmp_fast(pszClassName, "player_manager") == 0) {
        return true;
    }
    return false;
}

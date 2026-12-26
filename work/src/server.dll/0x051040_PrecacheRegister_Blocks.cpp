// Precache registration blocks of server.dll with an empty resource list: one dynamic initializer per block
// (each block came from its own translation unit; every member below is its own instantiation).
// Recipe: 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast (game area). Layout and evidence:
// include/w177_precache_register.h. Global and getter names are placeholders derived from the block names.
#include "include/w177_precache_register.h"

// src: FUN_051040 (server.dll 0x051040, 144 B): dynamic initializer of the precache block "ClientGamePrecache_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\server_stubs.cpp" line 18 (registration record in .data)
inline const PrecacheList_t* ClientGamePrecache_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_ClientGamePrecachePrecacheRegister = { "ClientGamePrecache_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\server_stubs.cpp", 18 };
PrecacheRegister_t* g_pClientGamePrecachePrecacheRegister = RegisterPrecacheList(&g_ClientGamePrecachePrecacheRegister, ClientGamePrecache_GetPrecacheList());

// src: FUN_063e10 (server.dll 0x063e10, 144 B): dynamic initializer of the precache block "LoopModeGame_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\loopmodegame.cpp" line 554 (registration record in .data)
inline const PrecacheList_t* LoopModeGame_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_LoopModeGamePrecacheRegister = { "LoopModeGame_server", nullptr, nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\loopmodegame.cpp", 554 };
PrecacheRegister_t* g_pLoopModeGamePrecacheRegister = RegisterPrecacheList(&g_LoopModeGamePrecacheRegister, LoopModeGame_GetPrecacheList());

// src: FUN_066430 (server.dll 0x066430, 144 B): dynamic initializer of the precache block "WeaponResources_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\basecombatweapon.cpp" line 46 (registration record in .data)
inline const PrecacheList_t* WeaponResources_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_WeaponResourcesPrecacheRegister = { "WeaponResources_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\basecombatweapon.cpp", 46 };
PrecacheRegister_t* g_pWeaponResourcesPrecacheRegister = RegisterPrecacheList(&g_WeaponResourcesPrecacheRegister, WeaponResources_GetPrecacheList());

// src: FUN_068600 (server.dll 0x068600, 144 B): dynamic initializer of the precache block "ClientPrecacheRegistry_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\client.cpp" line 388 (registration record in .data)
inline const PrecacheList_t* ClientPrecacheRegistry_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_ClientPrecacheRegistryPrecacheRegister = { "ClientPrecacheRegistry_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\client.cpp", 388 };
PrecacheRegister_t* g_pClientPrecacheRegistryPrecacheRegister = RegisterPrecacheList(&g_ClientPrecacheRegistryPrecacheRegister, ClientPrecacheRegistry_GetPrecacheList());

// src: FUN_07a4b0 (server.dll 0x07a4b0, 144 B): dynamic initializer of the precache block "PhysFrictionEffectPrecache_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\physics_shared.cpp" line 50 (registration record in .data)
inline const PrecacheList_t* PhysFrictionEffectPrecache_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PhysFrictionEffectPrecachePrecacheRegister = { "PhysFrictionEffectPrecache_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\physics_shared.cpp", 50 };
PrecacheRegister_t* g_pPhysFrictionEffectPrecachePrecacheRegister = RegisterPrecacheList(&g_PhysFrictionEffectPrecachePrecacheRegister, PhysFrictionEffectPrecache_GetPrecacheList());

// src: FUN_090440 (server.dll 0x090440, 144 B): dynamic initializer of the precache block "PrecacheEffectBubbles_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_bubbles.cpp" line 30 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectBubbles_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectBubblesPrecacheRegister = { "PrecacheEffectBubbles_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_bubbles.cpp", 30 };
PrecacheRegister_t* g_pPrecacheEffectBubblesPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectBubblesPrecacheRegister, PrecacheEffectBubbles_GetPrecacheList());

// src: FUN_0905d0 (server.dll 0x0905d0, 144 B): dynamic initializer of the precache block "PrecacheEffectBubbleTrail_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_bubbletrail.cpp" line 34 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectBubbleTrail_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectBubbleTrailPrecacheRegister = { "PrecacheEffectBubbleTrail_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_bubbletrail.cpp", 34 };
PrecacheRegister_t* g_pPrecacheEffectBubbleTrailPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectBubbleTrailPrecacheRegister, PrecacheEffectBubbleTrail_GetPrecacheList());

// src: FUN_090920 (server.dll 0x090920, 144 B): dynamic initializer of the precache block "PrecacheEffectEnergySplash_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_energysplash.cpp" line 34 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectEnergySplash_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectEnergySplashPrecacheRegister = { "PrecacheEffectEnergySplash_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_energysplash.cpp", 34 };
PrecacheRegister_t* g_pPrecacheEffectEnergySplashPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectEnergySplashPrecacheRegister, PrecacheEffectEnergySplash_GetPrecacheList());

// src: FUN_090bb0 (server.dll 0x090bb0, 144 B): dynamic initializer of the precache block "CTEFizz_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_fizz.cpp" line 36 (registration record in .data)
inline const PrecacheList_t* CTEFizz_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_CTEFizzPrecacheRegister = { "CTEFizz_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_fizz.cpp", 36 };
PrecacheRegister_t* g_pCTEFizzPrecacheRegister = RegisterPrecacheList(&g_CTEFizzPrecacheRegister, CTEFizz_GetPrecacheList());

// src: FUN_090f00 (server.dll 0x090f00, 144 B): dynamic initializer of the precache block "CTEGlowSprite_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_glowsprite.cpp" line 38 (registration record in .data)
inline const PrecacheList_t* CTEGlowSprite_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_CTEGlowSpritePrecacheRegister = { "CTEGlowSprite_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_glowsprite.cpp", 38 };
PrecacheRegister_t* g_pCTEGlowSpritePrecacheRegister = RegisterPrecacheList(&g_CTEGlowSpritePrecacheRegister, CTEGlowSprite_GetPrecacheList());

// src: FUN_091270 (server.dll 0x091270, 144 B): dynamic initializer of the precache block "CTELargeFunnel_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_largefunnel.cpp" line 31 (registration record in .data)
inline const PrecacheList_t* CTELargeFunnel_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_CTELargeFunnelPrecacheRegister = { "CTELargeFunnel_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_largefunnel.cpp", 31 };
PrecacheRegister_t* g_pCTELargeFunnelPrecacheRegister = RegisterPrecacheList(&g_CTELargeFunnelPrecacheRegister, CTELargeFunnel_GetPrecacheList());

// src: FUN_091780 (server.dll 0x091780, 144 B): dynamic initializer of the precache block "PrecacheTESmoke_server"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_smoke.cpp" line 32 (registration record in .data)
inline const PrecacheList_t* PrecacheTESmoke_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheTESmokePrecacheRegister = { "PrecacheTESmoke_server", "GameSessionManifest_server", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_smoke.cpp", 32 };
PrecacheRegister_t* g_pPrecacheTESmokePrecacheRegister = RegisterPrecacheList(&g_PrecacheTESmokePrecacheRegister, PrecacheTESmoke_GetPrecacheList());

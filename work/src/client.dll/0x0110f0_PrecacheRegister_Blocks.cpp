// Precache registration blocks of client.dll with an empty resource list: one dynamic initializer per block
// (each block came from its own translation unit; every member below is its own instantiation).
// Recipe: 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast (game area). Layout and evidence:
// include/w177_precache_register.h. Global and getter names are placeholders derived from the block names.
#include "../server.dll/include/w177_precache_register.h"

// src: FUN_0110f0 (client.dll 0x0110f0, 144 B): dynamic initializer of the precache block "PrecacheDACHUDTutorial_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\panorama\\dac_ui_hud_tutorial.cpp" line 17 (registration record in .data)
inline const PrecacheList_t* PrecacheDACHUDTutorial_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheDACHUDTutorialPrecacheRegister = { "PrecacheDACHUDTutorial_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\panorama\\dac_ui_hud_tutorial.cpp", 17 };
PrecacheRegister_t* g_pPrecacheDACHUDTutorialPrecacheRegister = RegisterPrecacheList(&g_PrecacheDACHUDTutorialPrecacheRegister, PrecacheDACHUDTutorial_GetPrecacheList());

// src: FUN_03b450 (client.dll 0x03b450, 144 B): dynamic initializer of the precache block "LoopModeGame_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\loopmodegame.cpp" line 554 (registration record in .data)
inline const PrecacheList_t* LoopModeGame_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_LoopModeGamePrecacheRegister = { "LoopModeGame_client", nullptr, nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\loopmodegame.cpp", 554 };
PrecacheRegister_t* g_pLoopModeGamePrecacheRegister = RegisterPrecacheList(&g_LoopModeGamePrecacheRegister, LoopModeGame_GetPrecacheList());

// src: FUN_03b650 (client.dll 0x03b650, 144 B): dynamic initializer of the precache block "ParticleEffect_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\particle_system.cpp" line 674 (registration record in .data)
inline const PrecacheList_t* ParticleEffect_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_ParticleEffect_globalPrecacheRegister = { "ParticleEffect_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\particle_system.cpp", 674 };
PrecacheRegister_t* g_pParticleEffect_globalPrecacheRegister = RegisterPrecacheList(&g_ParticleEffect_globalPrecacheRegister, ParticleEffect_global_GetPrecacheList());

// src: FUN_03b720 (client.dll 0x03b720, 144 B): dynamic initializer of the precache block "ParticleEffectStop_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\particle_system.cpp" line 709 (registration record in .data)
inline const PrecacheList_t* ParticleEffectStop_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_ParticleEffectStop_globalPrecacheRegister = { "ParticleEffectStop_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\particle_system.cpp", 709 };
PrecacheRegister_t* g_pParticleEffectStop_globalPrecacheRegister = RegisterPrecacheList(&g_ParticleEffectStop_globalPrecacheRegister, ParticleEffectStop_global_GetPrecacheList());

// src: FUN_03ed10 (client.dll 0x03ed10, 144 B): dynamic initializer of the precache block "WeaponSprites_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\world.cpp" line 48 (registration record in .data)
inline const PrecacheList_t* WeaponSprites_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_WeaponSpritesPrecacheRegister = { "WeaponSprites_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\world.cpp", 48 };
PrecacheRegister_t* g_pWeaponSpritesPrecacheRegister = RegisterPrecacheList(&g_WeaponSpritesPrecacheRegister, WeaponSprites_GetPrecacheList());

// src: FUN_03fd20 (client.dll 0x03fd20, 144 B): dynamic initializer of the precache block "PrecacheWaterWake_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_basecombatcharacter.cpp" line 106 (registration record in .data)
inline const PrecacheList_t* PrecacheWaterWake_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheWaterWakePrecacheRegister = { "PrecacheWaterWake_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_basecombatcharacter.cpp", 106 };
PrecacheRegister_t* g_pPrecacheWaterWakePrecacheRegister = RegisterPrecacheList(&g_PrecacheWaterWakePrecacheRegister, PrecacheWaterWake_GetPrecacheList());

// src: FUN_0449b0 (client.dll 0x0449b0, 144 B): dynamic initializer of the precache block "PrecacheRopes_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_rope.cpp" line 34 (registration record in .data)
inline const PrecacheList_t* PrecacheRopes_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheRopesPrecacheRegister = { "PrecacheRopes_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_rope.cpp", 34 };
PrecacheRegister_t* g_pPrecacheRopesPrecacheRegister = RegisterPrecacheList(&g_PrecacheRopesPrecacheRegister, PrecacheRopes_GetPrecacheList());

// src: FUN_0450a0 (client.dll 0x0450a0, 144 B): dynamic initializer of the precache block "ShakeRopes_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_rope.cpp" line 922 (registration record in .data)
inline const PrecacheList_t* ShakeRopes_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_ShakeRopes_globalPrecacheRegister = { "ShakeRopes_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_rope.cpp", 922 };
PrecacheRegister_t* g_pShakeRopes_globalPrecacheRegister = RegisterPrecacheList(&g_ShakeRopes_globalPrecacheRegister, ShakeRopes_global_GetPrecacheList());

// src: FUN_04bf20 (client.dll 0x04bf20, 144 B): dynamic initializer of the precache block "DecalGameSystemManifest_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\decalgamesystem.cpp" line 52 (registration record in .data)
inline const PrecacheList_t* DecalGameSystemManifest_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_DecalGameSystemManifestPrecacheRegister = { "DecalGameSystemManifest_client", nullptr, nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\decalgamesystem.cpp", 52 };
PrecacheRegister_t* g_pDecalGameSystemManifestPrecacheRegister = RegisterPrecacheList(&g_DecalGameSystemManifestPrecacheRegister, DecalGameSystemManifest_GetPrecacheList());

// src: FUN_04d0d0 (client.dll 0x04d0d0, 144 B): dynamic initializer of the precache block "PrecacheEffectBloodSpray_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_blood.cpp" line 28 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectBloodSpray_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectBloodSprayPrecacheRegister = { "PrecacheEffectBloodSpray_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_blood.cpp", 28 };
PrecacheRegister_t* g_pPrecacheEffectBloodSprayPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectBloodSprayPrecacheRegister, PrecacheEffectBloodSpray_GetPrecacheList());

// src: FUN_04d1a0 (client.dll 0x04d1a0, 144 B): dynamic initializer of the precache block "bloodspray_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_blood.cpp" line 140 (registration record in .data)
inline const PrecacheList_t* Bloodspray_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_Bloodspray_globalPrecacheRegister = { "bloodspray_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_blood.cpp", 140 };
PrecacheRegister_t* g_pBloodspray_globalPrecacheRegister = RegisterPrecacheList(&g_Bloodspray_globalPrecacheRegister, Bloodspray_global_GetPrecacheList());

// src: FUN_04d270 (client.dll 0x04d270, 144 B): dynamic initializer of the precache block "BloodImpact_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_blood.cpp" line 179 (registration record in .data)
inline const PrecacheList_t* BloodImpact_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_BloodImpact_globalPrecacheRegister = { "BloodImpact_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_blood.cpp", 179 };
PrecacheRegister_t* g_pBloodImpact_globalPrecacheRegister = RegisterPrecacheList(&g_BloodImpact_globalPrecacheRegister, BloodImpact_global_GetPrecacheList());

// src: FUN_04d340 (client.dll 0x04d340, 144 B): dynamic initializer of the precache block "HunterDamage_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_blood.cpp" line 203 (registration record in .data)
inline const PrecacheList_t* HunterDamage_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_HunterDamage_globalPrecacheRegister = { "HunterDamage_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_blood.cpp", 203 };
PrecacheRegister_t* g_pHunterDamage_globalPrecacheRegister = RegisterPrecacheList(&g_HunterDamage_globalPrecacheRegister, HunterDamage_global_GetPrecacheList());

// src: FUN_04d510 (client.dll 0x04d510, 144 B): dynamic initializer of the precache block "Explosion_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_explosion.cpp" line 312 (registration record in .data)
inline const PrecacheList_t* Explosion_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_Explosion_globalPrecacheRegister = { "Explosion_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_explosion.cpp", 312 };
PrecacheRegister_t* g_pExplosion_globalPrecacheRegister = RegisterPrecacheList(&g_Explosion_globalPrecacheRegister, Explosion_global_GetPrecacheList());

// src: FUN_04d5f0 (client.dll 0x04d5f0, 144 B): dynamic initializer of the precache block "WaterSurfaceExplosion_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_explosion.cpp" line 455 (registration record in .data)
inline const PrecacheList_t* WaterSurfaceExplosion_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_WaterSurfaceExplosion_globalPrecacheRegister = { "WaterSurfaceExplosion_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_explosion.cpp", 455 };
PrecacheRegister_t* g_pWaterSurfaceExplosion_globalPrecacheRegister = RegisterPrecacheList(&g_WaterSurfaceExplosion_globalPrecacheRegister, WaterSurfaceExplosion_global_GetPrecacheList());

// src: FUN_04d6d0 (client.dll 0x04d6d0, 144 B): dynamic initializer of the precache block "HelicopterMegaBomb_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_explosion.cpp" line 492 (registration record in .data)
inline const PrecacheList_t* HelicopterMegaBomb_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_HelicopterMegaBomb_globalPrecacheRegister = { "HelicopterMegaBomb_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_explosion.cpp", 492 };
PrecacheRegister_t* g_pHelicopterMegaBomb_globalPrecacheRegister = RegisterPrecacheList(&g_HelicopterMegaBomb_globalPrecacheRegister, HelicopterMegaBomb_global_GetPrecacheList());

// src: FUN_04d8b0 (client.dll 0x04d8b0, 144 B): dynamic initializer of the precache block "RagdollImpact_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_impact.cpp" line 260 (registration record in .data)
inline const PrecacheList_t* RagdollImpact_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_RagdollImpact_globalPrecacheRegister = { "RagdollImpact_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_impact.cpp", 260 };
PrecacheRegister_t* g_pRagdollImpact_globalPrecacheRegister = RegisterPrecacheList(&g_RagdollImpact_globalPrecacheRegister, RagdollImpact_global_GetPrecacheList());

// src: FUN_04da40 (client.dll 0x04da40, 144 B): dynamic initializer of the precache block "Tracer_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_tracer.cpp" line 173 (registration record in .data)
inline const PrecacheList_t* Tracer_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_Tracer_globalPrecacheRegister = { "Tracer_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_tracer.cpp", 173 };
PrecacheRegister_t* g_pTracer_globalPrecacheRegister = RegisterPrecacheList(&g_Tracer_globalPrecacheRegister, Tracer_global_GetPrecacheList());

// src: FUN_04db10 (client.dll 0x04db10, 144 B): dynamic initializer of the precache block "ParticleTracer_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_tracer.cpp" line 292 (registration record in .data)
inline const PrecacheList_t* ParticleTracer_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_ParticleTracer_globalPrecacheRegister = { "ParticleTracer_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_tracer.cpp", 292 };
PrecacheRegister_t* g_pParticleTracer_globalPrecacheRegister = RegisterPrecacheList(&g_ParticleTracer_globalPrecacheRegister, ParticleTracer_global_GetPrecacheList());

// src: FUN_04dbe0 (client.dll 0x04dbe0, 144 B): dynamic initializer of the precache block "TracerSound_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_tracer.cpp" line 307 (registration record in .data)
inline const PrecacheList_t* TracerSound_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_TracerSound_globalPrecacheRegister = { "TracerSound_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_tracer.cpp", 307 };
PrecacheRegister_t* g_pTracerSound_globalPrecacheRegister = RegisterPrecacheList(&g_TracerSound_globalPrecacheRegister, TracerSound_global_GetPrecacheList());

// src: FUN_04dcf0 (client.dll 0x04dcf0, 144 B): dynamic initializer of the precache block "watersplash_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_water.cpp" line 248 (registration record in .data)
inline const PrecacheList_t* Watersplash_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_Watersplash_globalPrecacheRegister = { "watersplash_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_water.cpp", 248 };
PrecacheRegister_t* g_pWatersplash_globalPrecacheRegister = RegisterPrecacheList(&g_Watersplash_globalPrecacheRegister, Watersplash_global_GetPrecacheList());

// src: FUN_04ddc0 (client.dll 0x04ddc0, 144 B): dynamic initializer of the precache block "watersplashquiet_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_water.cpp" line 271 (registration record in .data)
inline const PrecacheList_t* Watersplashquiet_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_Watersplashquiet_globalPrecacheRegister = { "watersplashquiet_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_water.cpp", 271 };
PrecacheRegister_t* g_pWatersplashquiet_globalPrecacheRegister = RegisterPrecacheList(&g_Watersplashquiet_globalPrecacheRegister, Watersplashquiet_global_GetPrecacheList());

// src: FUN_04de90 (client.dll 0x04de90, 144 B): dynamic initializer of the precache block "gunshotsplash_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_water.cpp" line 291 (registration record in .data)
inline const PrecacheList_t* Gunshotsplash_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_Gunshotsplash_globalPrecacheRegister = { "gunshotsplash_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_water.cpp", 291 };
PrecacheRegister_t* g_pGunshotsplash_globalPrecacheRegister = RegisterPrecacheList(&g_Gunshotsplash_globalPrecacheRegister, Gunshotsplash_global_GetPrecacheList());

// src: FUN_04df60 (client.dll 0x04df60, 144 B): dynamic initializer of the precache block "waterripple_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_water.cpp" line 312 (registration record in .data)
inline const PrecacheList_t* Waterripple_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_Waterripple_globalPrecacheRegister = { "waterripple_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_water.cpp", 312 };
PrecacheRegister_t* g_pWaterripple_globalPrecacheRegister = RegisterPrecacheList(&g_Waterripple_globalPrecacheRegister, Waterripple_global_GetPrecacheList());

// src: FUN_04e3a0 (client.dll 0x04e3a0, 144 B): dynamic initializer of the precache block "PrecacheEffectGlow_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\glow_overlay.cpp" line 20 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectGlow_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectGlowPrecacheRegister = { "PrecacheEffectGlow_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\glow_overlay.cpp", 20 };
PrecacheRegister_t* g_pPrecacheEffectGlowPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectGlowPrecacheRegister, PrecacheEffectGlow_GetPrecacheList());

// src: FUN_051650 (client.dll 0x051650, 144 B): dynamic initializer of the precache block "PhysFrictionEffectPrecache_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\physics_shared.cpp" line 50 (registration record in .data)
inline const PrecacheList_t* PhysFrictionEffectPrecache_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PhysFrictionEffectPrecachePrecacheRegister = { "PhysFrictionEffectPrecache_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\physics_shared.cpp", 50 };
PrecacheRegister_t* g_pPhysFrictionEffectPrecachePrecacheRegister = RegisterPrecacheList(&g_PhysFrictionEffectPrecachePrecacheRegister, PhysFrictionEffectPrecache_GetPrecacheList());

// src: FUN_0594a0 (client.dll 0x0594a0, 144 B): dynamic initializer of the precache block "PrecacheEffectWarp_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\warp_overlay.cpp" line 17 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectWarp_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectWarpPrecacheRegister = { "PrecacheEffectWarp_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\warp_overlay.cpp", 17 };
PrecacheRegister_t* g_pPrecacheEffectWarpPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectWarpPrecacheRegister, PrecacheEffectWarp_GetPrecacheList());

// src: FUN_05b050 (client.dll 0x05b050, 144 B): dynamic initializer of the precache block "GlassImpact_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_impact_effects.cpp" line 78 (registration record in .data)
inline const PrecacheList_t* GlassImpact_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_GlassImpact_globalPrecacheRegister = { "GlassImpact_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_impact_effects.cpp", 78 };
PrecacheRegister_t* g_pGlassImpact_globalPrecacheRegister = RegisterPrecacheList(&g_GlassImpact_globalPrecacheRegister, GlassImpact_global_GetPrecacheList());

// src: FUN_05b330 (client.dll 0x05b330, 144 B): dynamic initializer of the precache block "MuzzleFlash_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx.cpp" line 89 (registration record in .data)
inline const PrecacheList_t* MuzzleFlash_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_MuzzleFlash_globalPrecacheRegister = { "MuzzleFlash_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx.cpp", 89 };
PrecacheRegister_t* g_pMuzzleFlash_globalPrecacheRegister = RegisterPrecacheList(&g_MuzzleFlash_globalPrecacheRegister, MuzzleFlash_global_GetPrecacheList());

// src: FUN_05b400 (client.dll 0x05b400, 144 B): dynamic initializer of the precache block "TeslaHitboxes_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx.cpp" line 153 (registration record in .data)
inline const PrecacheList_t* TeslaHitboxes_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_TeslaHitboxes_globalPrecacheRegister = { "TeslaHitboxes_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx.cpp", 153 };
PrecacheRegister_t* g_pTeslaHitboxes_globalPrecacheRegister = RegisterPrecacheList(&g_TeslaHitboxes_globalPrecacheRegister, TeslaHitboxes_global_GetPrecacheList());

// src: FUN_05b5a0 (client.dll 0x05b5a0, 144 B): dynamic initializer of the precache block "ManhackSparks_global_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_sparks.cpp" line 91 (registration record in .data)
inline const PrecacheList_t* ManhackSparks_global_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_ManhackSparks_globalPrecacheRegister = { "ManhackSparks_global_client", "LoopModeGameStartup", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\fx_sparks.cpp", 91 };
PrecacheRegister_t* g_pManhackSparks_globalPrecacheRegister = RegisterPrecacheList(&g_ManhackSparks_globalPrecacheRegister, ManhackSparks_global_GetPrecacheList());

// src: FUN_05bc00 (client.dll 0x05bc00, 144 B): dynamic initializer of the precache block "PrecacheEffectBubbles_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_bubbles.cpp" line 30 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectBubbles_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectBubblesPrecacheRegister = { "PrecacheEffectBubbles_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_bubbles.cpp", 30 };
PrecacheRegister_t* g_pPrecacheEffectBubblesPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectBubblesPrecacheRegister, PrecacheEffectBubbles_GetPrecacheList());

// src: FUN_05bd90 (client.dll 0x05bd90, 144 B): dynamic initializer of the precache block "PrecacheEffectBubbleTrail_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_bubbletrail.cpp" line 34 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectBubbleTrail_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectBubbleTrailPrecacheRegister = { "PrecacheEffectBubbleTrail_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_bubbletrail.cpp", 34 };
PrecacheRegister_t* g_pPrecacheEffectBubbleTrailPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectBubbleTrailPrecacheRegister, PrecacheEffectBubbleTrail_GetPrecacheList());

// src: FUN_05c180 (client.dll 0x05c180, 144 B): dynamic initializer of the precache block "PrecacheEffectEnergySplash_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_energysplash.cpp" line 34 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectEnergySplash_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectEnergySplashPrecacheRegister = { "PrecacheEffectEnergySplash_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_energysplash.cpp", 34 };
PrecacheRegister_t* g_pPrecacheEffectEnergySplashPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectEnergySplashPrecacheRegister, PrecacheEffectEnergySplash_GetPrecacheList());

// src: FUN_05c410 (client.dll 0x05c410, 144 B): dynamic initializer of the precache block "CTEFizz_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_fizz.cpp" line 36 (registration record in .data)
inline const PrecacheList_t* CTEFizz_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_CTEFizzPrecacheRegister = { "CTEFizz_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_fizz.cpp", 36 };
PrecacheRegister_t* g_pCTEFizzPrecacheRegister = RegisterPrecacheList(&g_CTEFizzPrecacheRegister, CTEFizz_GetPrecacheList());

// src: FUN_05c670 (client.dll 0x05c670, 144 B): dynamic initializer of the precache block "PrecacheEffectGlassShatter_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_glassshatter.cpp" line 36 (registration record in .data)
inline const PrecacheList_t* PrecacheEffectGlassShatter_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheEffectGlassShatterPrecacheRegister = { "PrecacheEffectGlassShatter_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_glassshatter.cpp", 36 };
PrecacheRegister_t* g_pPrecacheEffectGlassShatterPrecacheRegister = RegisterPrecacheList(&g_PrecacheEffectGlassShatterPrecacheRegister, PrecacheEffectGlassShatter_GetPrecacheList());

// src: FUN_05c850 (client.dll 0x05c850, 144 B): dynamic initializer of the precache block "CTEGlowSprite_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_glowsprite.cpp" line 38 (registration record in .data)
inline const PrecacheList_t* CTEGlowSprite_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_CTEGlowSpritePrecacheRegister = { "CTEGlowSprite_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_glowsprite.cpp", 38 };
PrecacheRegister_t* g_pCTEGlowSpritePrecacheRegister = RegisterPrecacheList(&g_CTEGlowSpritePrecacheRegister, CTEGlowSprite_GetPrecacheList());

// src: FUN_05cac0 (client.dll 0x05cac0, 144 B): dynamic initializer of the precache block "CTELargeFunnel_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_largefunnel.cpp" line 31 (registration record in .data)
inline const PrecacheList_t* CTELargeFunnel_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_CTELargeFunnelPrecacheRegister = { "CTELargeFunnel_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_largefunnel.cpp", 31 };
PrecacheRegister_t* g_pCTELargeFunnelPrecacheRegister = RegisterPrecacheList(&g_CTELargeFunnelPrecacheRegister, CTELargeFunnel_GetPrecacheList());

// src: FUN_05cc40 (client.dll 0x05cc40, 144 B): dynamic initializer of the precache block "TE_MuzzleFlash_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_muzzleflash.cpp" line 34 (registration record in .data)
inline const PrecacheList_t* TE_MuzzleFlash_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_TE_MuzzleFlashPrecacheRegister = { "TE_MuzzleFlash_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_muzzleflash.cpp", 34 };
PrecacheRegister_t* g_pTE_MuzzleFlashPrecacheRegister = RegisterPrecacheList(&g_TE_MuzzleFlashPrecacheRegister, TE_MuzzleFlash_GetPrecacheList());

// src: FUN_05cf00 (client.dll 0x05cf00, 144 B): dynamic initializer of the precache block "PrecachePlayerDecal_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_playerdecal.cpp" line 35 (registration record in .data)
inline const PrecacheList_t* PrecachePlayerDecal_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecachePlayerDecalPrecacheRegister = { "PrecachePlayerDecal_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_playerdecal.cpp", 35 };
PrecacheRegister_t* g_pPrecachePlayerDecalPrecacheRegister = RegisterPrecacheList(&g_PrecachePlayerDecalPrecacheRegister, PrecachePlayerDecal_GetPrecacheList());

// src: FUN_05d170 (client.dll 0x05d170, 144 B): dynamic initializer of the precache block "PrecacheTESmoke_client"
// src: str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_smoke.cpp" line 32 (registration record in .data)
inline const PrecacheList_t* PrecacheTESmoke_GetPrecacheList()
{
    static const PrecacheList_t s_List = { {} };
    return &s_List;
}

PrecacheRegister_t g_PrecacheTESmokePrecacheRegister = { "PrecacheTESmoke_client", "GameSessionManifest_client", nullptr,
    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\te\\te_smoke.cpp", 32 };
PrecacheRegister_t* g_pPrecacheTESmokePrecacheRegister = RegisterPrecacheList(&g_PrecacheTESmokePrecacheRegister, PrecacheTESmoke_GetPrecacheList());

// src: RTTI (.?AVCTerrainParticleEffectModifier@@ in server.dll, COL off=0x0);
//      str ("Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning).
// Reconstructed Source 2 server CTerrainParticleEffectModifier method (1 RVA / 139 B):
//   Precache (0x999df0, 139 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_terrain_particle_modifier.h"

// server.dll:0x999df0 (139 B)
void CTerrainParticleEffectModifier::Precache(TerrainParticleModifierDetail::CTerrainPrecacheContext* pContext) {
    const char* pszPath = m_pszParticle ? m_pszParticle : "";
    TerrainParticleModifierDetail::IParticlePrecacher* pPrecacher = pContext->m_pPrecacher;
    if (!pPrecacher) {
        pPrecacher = TerrainParticleModifierDetail::g_pTerrainEntitySystem->m_pDefaultPrecacher;
    }
    if (pPrecacher->IsPrecacheSkipped()) {
        return;
    }
    if (!V_GetFileExtension(pszPath) && !V_GetFileExtension(pszPath)) {
        Warning("Attempted to find unknown particle system \"%s\"\n", pszPath);
        return;
    }
    pPrecacher->PrecacheParticleSystem(pszPath);
}

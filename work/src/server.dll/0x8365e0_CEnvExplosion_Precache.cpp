// src: RTTI .?AVCEnvExplosion@@ slot 5; the effect of every explosion type, then the custom effect.
#include "source2/server_env_explosion.h"
#include "include/particle_system_precache.h"

enum { EXPLOSION_TYPE_COUNT = 16 }; // guess: name; the table 0xedf330 has 16 entries, the last two empty
extern const char* const g_pszExplosionEffects[EXPLOSION_TYPE_COUNT]; // src: server.dll:0xedf330 ("particles/entity/env_explosion/explosion_*.vpcf"); guess: name

// guess: name
inline const char* ExplosionEffectName(int nExplosionType) {
    if (nExplosionType < 0 || nExplosionType >= EXPLOSION_TYPE_COUNT)
        return nullptr;
    return g_pszExplosionEffects[nExplosionType];
}

inline void PrecacheNamedEffect(const char* pszEffect, CEntityPrecacheContext* pContext) {
    if (pszEffect && pszEffect[0] != '\0')
        PrecacheParticleSystemResource(pszEffect, pContext->m_pManifest);
}

// server.dll:0x8365e0 (313 B)
void CEnvExplosion::Precache(CEntityPrecacheContext* pContext) {
    EntityInstance_Precache(this, pContext);
    for (int i = 0; i < EXPLOSION_TYPE_COUNT; i++)
        PrecacheNamedEffect(ExplosionEffectName(i), pContext);
    PrecacheNamedEffect(m_iszCustomEffectName.m_pString, pContext);
}

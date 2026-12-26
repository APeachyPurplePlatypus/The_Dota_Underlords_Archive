// DispatchParticleEffect and client effects that call it, one /GL group: the callee does not read three of its parameters.
// src: public Source SDK game/shared/particle_parse.cpp, game/client/fx_blood.cpp, fx_explosion.cpp,
//      game/shared/util_shared.cpp (UTIL_IsLowViolence); client effect table client.dll:0x10bdf40 ("bloodspray", "HunterDamage"),
//      0x10be1c8 ("watersplashquiet"); fx_water.cpp (SplashCallback, FX_GunshotSplash).
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/tier1/convar.h"
#include "source2/client_particle_parse.h"
#include "source2/client_fx_explosion.h"
#include "source2/entity_handle_parts.h"
#include "source2/interfaces/iresourcesystem.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/mathlib_vecmat.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/resourcename.h"

extern "C" __declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
extern "C" __declspec(dllimport) void Warning(const char* pszFmt, ...);

extern ConVarRef violence_hblood; // src: client.dll:0x11634c8
extern ConVarRef violence_hgibs;  // src: client.dll:0x11634d8
extern ConVarRef violence_ablood; // src: client.dll:0x11634e8
extern ConVarRef violence_agibs;  // src: client.dll:0x11634f8
extern const QAngle vec3_angle;   // src: client.dll:0x111d0c0
void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: client.dll:0xad5b70

// guess: name. Null when the name has another type or the resource is unknown.
static inline ResourceHandle_t FindParticleSystemResource(IResourceSystem* pResourceSystem, const CResourceName& name) {
    if (!name.IsEmpty() && name.IsType(RESOURCE_TYPE_PARTICLE_SYSTEM) && pResourceSystem->GetResourceState(name)) {
        return pResourceSystem->FindOrRegisterResourceByName(name, false);
    }
    return nullptr;
}

typedef CWeakHandle<InfoForResourceTypeIParticleSystemDefinition> HParticleSystemDefinition; // guess: name

// Public SDK GetParticleSystemIndex, with a handle instead of the index.
static inline HParticleSystemDefinition GetParticleSystemIndex(const char* pszParticleName) {
    if (!pszParticleName) {
        return nullptr;
    }
    if (!V_GetFileExtension(pszParticleName)) {
        Warning("Attempted to find unknown particle system \"%s\"\n", pszParticleName);
        return nullptr;
    }
    return FindParticleSystemResource(g_pResourceSystem, CResourceName(pszParticleName));
}

// guess: name. A networked member is written only when it changes (every member that client.dll:0x868850 and 0x8686c0 set).
template <class T>
static inline void SetNetworkedMember(T& member, const T& value) {
    if (member != value) {
        member = value;
    }
}

// Public SDK DispatchParticleEffect(int iEffectIndex, Vector vecOrigin, Vector vecStart, QAngle vecAngles, CBaseEntity* pEntity, ...).
static inline void DispatchParticleEffect(HParticleSystemDefinition hEffect, Vector vecOrigin, Vector vecStart, QAngle vecAngles,
                                          C_BaseEntity* pEntity, bool bResetAllParticlesOnEntity, CSplitScreenSlot nSplitScreenPlayerSlot) {
    CEffectData data;
    SetNetworkedMember(data.m_nEffectIndex, reinterpret_cast<uint64_t>(hEffect.m_pBinding));
    SetNetworkedMember(data.m_vOrigin, vecOrigin);
    SetNetworkedMember(data.m_vStart, vecStart);
    SetNetworkedMember(data.m_vAngles, vecAngles);
    if (pEntity) {
        SetNetworkedMember(data.m_hEntity.m_Index, GetRefEHandleParts(pEntity).m_Index);
        SetNetworkedMember(data.m_fFlags, uint8_t(data.m_fFlags | PARTICLE_DISPATCH_FROM_ENTITY));
        SetNetworkedMember(data.m_nDamageType, uint32_t(PATTACH_CUSTOMORIGIN));
    }
    if (bResetAllParticlesOnEntity) {
        SetNetworkedMember(data.m_fFlags, uint8_t(data.m_fFlags | PARTICLE_DISPATCH_RESET_PARTICLES));
    }
    ParticleEffectCallback(data, nSplitScreenPlayerSlot);
}

// client.dll:0x868850 (625 B). A real neighbour of the group that does not match yet, so it has no row: shipped keeps the zero of the
// flags in sil across the calls of Vector::operator!= (0x90880); see work/notes/PARKED.md. All 28 calls of the module leave pEntity null, so the link removed the parameter and its branch.
void DispatchParticleEffect(const char* pszParticleName, Vector vecOrigin, QAngle vecAngles, C_BaseEntity* pEntity,
                            bool bResetAllParticlesOnEntity, CSplitScreenSlot nSplitScreenPlayerSlot, IRecipientFilter* pFilter,
                            bool bAllowDormantSpawn) {
    HParticleSystemDefinition hEffect = GetParticleSystemIndex(pszParticleName);
    DispatchParticleEffect(hEffect, vecOrigin, vecOrigin, vecAngles, pEntity, bResetAllParticlesOnEntity, nSplitScreenPlayerSlot);
}

static inline bool UTIL_IsLowViolence() {
    if (!violence_hblood.GetBool() || !violence_ablood.GetBool() || !violence_hgibs.GetBool() || !violence_agibs.GetBool()) {
        return true;
    }
    return g_pEngineClient->IsLowViolence();
}

// client.dll:0x84e340
void BloodSprayCallback(const CEffectData& data) {
    if (UTIL_IsLowViolence()) {
        return;
    }
    QAngle vecAngles;
    VectorAngles(data.m_vNormal, vecAngles);
    DispatchParticleEffect("bloodspray", data.m_vOrigin, vecAngles);
}

// client.dll:0x84e5a0
void HunterDamageCallback(const CEffectData& data) {
    QAngle vecAngles;
    VectorAngles(data.m_vNormal, vecAngles);
    DispatchParticleEffect("damage_hunter", data.m_vOrigin, vecAngles);
}

static const float WATER_EXPLOSION_DEBRIS_MIN_DEPTH = 128.0f; // guess: name

// client.dll:0x84f5e0
void C_WaterExplosionEffect::CreateCore() {
    QAngle vecAngles;
    VectorAngles(m_vecDirection, vecAngles);
    DispatchParticleEffect("water_explosion_effect_core", m_vecWaterSurface, vec3_angle);
}

// client.dll:0x84f650
void C_WaterExplosionEffect::CreateDebris() {
    if (m_flDepth > WATER_EXPLOSION_DEBRIS_MIN_DEPTH) {
        QAngle vecAngles;
        VectorAngles(m_vecDirection, vecAngles);
        DispatchParticleEffect("water_explosion_effect_debris", m_vecOrigin, vec3_angle);
    }
}

// client.dll:0x84f6d0
void C_WaterExplosionEffect::CreateMisc() {
    DispatchParticleEffect("splash_explosion", m_vecWaterSurface, vec3_angle);
    DispatchParticleEffect("splash", m_vecWaterSurface, vec3_angle);
}

extern ConVar cl_show_splashes; // src: client.dll:0x1172400

enum { FX_WATER_IN_SLIME = 0x1 }; // public SDK effect_dispatch_data.h

void FX_GunshotSlimeSplash(const Vector& origin, const Vector& normal, float scale); // client.dll:0x856ae0

// guess: name. The part of the public SDK's FX_GunshotSplash before its sound.
static inline void FX_GunshotSplashParticles(const Vector& origin, const Vector& normal) {
    if (!cl_show_splashes.GetBool()) {
        return;
    }
    QAngle vecAngles;
    VectorAngles(normal, vecAngles);
    DispatchParticleEffect("impact_water", origin, vecAngles, nullptr, true);
}

// client.dll:0x856e80
void WaterSplashQuietCallback(const CEffectData& data) {
    Vector normal;
    AngleVectors(data.m_vAngles, &normal, nullptr, nullptr);
    if (data.m_fFlags & FX_WATER_IN_SLIME) {
        FX_GunshotSlimeSplash(data.m_vOrigin, Vector(0, 0, 1), data.m_flScale);
    } else {
        FX_GunshotSplashParticles(data.m_vOrigin, Vector(0, 0, 1));
    }
}

// client.dll:0x84fc10
void C_MegaBombExplosionEffect::CreateMegaBombParticles() {
    QAngle vecAngles;
    VectorAngles(m_vecDirection, vecAngles);
    DispatchParticleEffect("explosion_megabomb", m_vecOrigin, vecAngles);
}

// client.dll:0x8c6810, registered as "ManhackSparks" (0x10c8108)
void ManhackSparksCallback(const CEffectData& data) {
    QAngle vecAngles;
    VectorAngles(data.m_vNormal, vecAngles);
    DispatchParticleEffect("manhack_sparks.vpcf", data.m_vOrigin, vecAngles);
}

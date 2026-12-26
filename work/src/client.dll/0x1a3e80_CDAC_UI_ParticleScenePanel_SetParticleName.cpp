// src: RTTI .?AVCDAC_UI_ParticleScenePanel@@ (vtable client.dll:0xd35df0)
#include "source2/client_ui_particle_scene_panel.h"
#include "source2/client_ui_unit_scene_panel.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern void DestroyEntityImmediate(CEntitySystem* pEntitySystem, CEntityInstance* pEntity); // src: client.dll:0xa52120 guess: name

// Entry index of an identity; the reserved entry without one. guess: name
static inline uint32_t GetEntryIndexOrInvalid(const CEntityIdentity* pIdentity) {
    uint32_t nIndex = CBaseHandle::ENT_ENTRY_MASK;
    if (pIdentity)
        nIndex = pIdentity->m_EHandle == CBaseHandle::INVALID_EHANDLE_INDEX ? CBaseHandle::ENT_ENTRY_MASK : pIdentity->m_EHandle & CBaseHandle::ENT_ENTRY_MASK;
    return nIndex;
}

// The explicit network state when the flags have one, otherwise the entry index. guess: name
static inline bool IsNetworkedEntity(const CEntityInstance* pEntity) {
    if (pEntity->m_pEntity->m_flags & 0x800)
        return (pEntity->m_pEntity->m_flags & 0x40) != 0;
    return GetEntryIndexOrInvalid(pEntity->m_pEntity) < 0x4000;
}

static inline void UTIL_RemoveImmediate(C_BaseEntity* pEntity) {
    if (pEntity && IsNetworkedEntity(pEntity)) {
        Warning("Tried to UTIL_RemoveImmediate a networked entity (%d/%s) on the client, the server controls lifespan, ignoring\n",
                pEntity->GetEntityIndex().m_nValue, pEntity->m_pEntity->GetClassname());
        return;
    }
    DestroyEntityImmediate(g_pEntitySystem, pEntity);
}

// client.dll:0x1a3e80 (292 B)
void CDAC_UI_ParticleScenePanel::SetParticleName(const char* pszParticleName) {
    OnSceneLoaded();
    m_sParticleName = pszParticleName;
    if (m_hParticleSystem.IsValid()) {
        UTIL_RemoveImmediate(EntityFromHandle(m_hParticleSystem));
        m_hParticleSystem = CBaseHandle();
    }
    OnSceneLoaded();
}

// src: vtable slot 11 of C_BaseEntity (RTTI, 0xe628d8). The C_BaseAnimating override (client.dll:0x5e6940) has the same body
//      expanded; the helpers are the ones of its source.

#include "../../include/source2/client_devtest_hierarchy.h"

static inline uint32_t GetEntityEntryIndex(const CEntityIdentity* pIdentity) {
    uint32_t nEntry = CBaseHandle::ENT_ENTRY_MASK;
    if (pIdentity) {
        uint32_t nHandle = pIdentity->m_EHandle;
        nEntry = nHandle == CBaseHandle::INVALID_EHANDLE_INDEX ? CBaseHandle::ENT_ENTRY_MASK : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
    }
    return nEntry;
}

// client.dll:0x7cab70 (221 B)
void C_BaseEntity::OnDormantStateChanged(int nOldState, int nNewState) {
    Hierarchy_EntityOnDormantStateChanged(this, nOldState, nNewState);
    if (m_pCollision) { // only a model entity has one
        bool bNetworked;
        if (m_pEntity->m_flags & 0x800u) {
            bNetworked = ((m_pEntity->m_flags >> 6) & 1u) != 0;
        } else {
            bNetworked = GetEntityEntryIndex(m_pEntity) < 0x4000u;
        }
        if (bNetworked) {
            CollisionRulesChanged();
        }
        if (nNewState != 0) {
            CGlowProperty& glow = static_cast<C_BaseModelEntity*>(this)->m_Glow;
            if (glow.m_pOverlayB) {
                g_pSceneSystem->DeleteSceneObject(glow.m_pOverlayB);
                glow.m_pOverlayB = nullptr;
            }
            if (glow.m_pOverlayA) {
                g_pSceneSystem->DeleteSceneObject(glow.m_pOverlayA);
                glow.m_pOverlayA = nullptr;
            }
        }
    }
    OnShadowEffectChanged();
    Hierarchy_UpdateParticles(m_Particles, nNewState == 1);
}

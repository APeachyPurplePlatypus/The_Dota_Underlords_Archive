// src: RTTI (.?AVC_DACMapProp@@ in client.dll:0x61cb40, 0x61cee0, 0x61e9f0, 0x61ea90)
// Reconstructed C_DACMapProp methods: OnPropSpawn, UpdateOnRemove, UpdateThinkSchedule, ClientThink.

#include "../../include/source2/client_dac_map_prop.h"

// forceinline: intrusive particle link unlink inlined twice in client.dll:0x61cee0
static __forceinline void UnlinkMapPropParticle(CDacWpParticleLink& link) {
    CDacWpParticleList* pOwner = link.m_pOwner;
    if (pOwner) {
        if (link.m_pPrev) {
            link.m_pPrev->m_pNext = link.m_pNext;
            if (link.m_pNext) {
                link.m_pNext->m_pPrev = link.m_pPrev;
            }
        } else if (pOwner->m_pHead == &link) {
            CDacWpParticleLink* pNext = link.m_pNext;
            pOwner->m_pHead = pNext;
            if (pNext) {
                pNext->m_pPrev = nullptr;
            }
        }
        link.m_pPrev = nullptr;
        link.m_pNext = nullptr;
        link.m_pOwner = nullptr;
    }
}

void C_DACMapProp::OnPropSpawn() {
    DacMapProp_DynamicPropSpawn(this);
    g_DacMapProps.Add(this);
    m_sEffectName.Set("");
    ApplyStyle(m_nStyleState);
    g_DacMapPropThinks.SetNextClientThink(GetEntityHandle(), 0, &DacMapProp_ClientThinkThunk, -1293.0f);
}

void C_DACMapProp::UpdateOnRemove() {
    BaseUpdateOnRemove();

    if (m_hParticleA.m_pOwner) {
        DacMapProp_StopParticle(m_hParticleA.m_pOwner, false, true, true, true);
        UnlinkMapPropParticle(m_hParticleA);
    }

    if (m_hParticleB.m_pOwner) {
        DacMapProp_StopParticle(m_hParticleB.m_pOwner, false, true, true, true);
        UnlinkMapPropParticle(m_hParticleB);
    }

    g_DacMapProps.Remove(this);
}

void C_DACMapProp::UpdateThinkSchedule() {
    if (m_nPropState == 3) {
        g_DacMapPropThinks.SetNextClientThink(GetEntityHandle(), 0, &DacMapProp_ClientThinkThunk, -1.0f);
        return;
    }
    if (m_nPropState != 7 && m_nThinkState != 3) {
        g_DacMapPropThinks.SetNextClientThink(GetEntityHandle(), 0, &DacMapProp_ClientThinkThunk, -1293.0f);
        m_nThinkState = 3;
    }
}

void C_DACMapProp::ClientThink() {
    DacMapProp_DynamicPropClientThink(this);
    UpdatePropState();
}

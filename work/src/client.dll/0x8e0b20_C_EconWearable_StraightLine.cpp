// src: RTTI (.?AVC_EconWearable@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Names: public SDK econ_wearable.h and the vtable slots (client.dll:0xeb9518). C_EconWearable virtual methods (5 RVAs):
//   OnDormantStateChanged (0x8e0b20, 75 B), ClientThink (0x936410, 76 B),
//   SetWearableModel (0x9358b0, 98 B), UnEquip (0x632560, 129 B),
//   OnShadowEffectChanged (0x936380, 142 B).
// Compiler: MSVC 14.29.30148, profile valve, game flags.

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "include/w193_entity_lookup.h"

struct CWearableRenderRegistry {
    uint64_t m_nState;
    void RegisterHandle(uint32_t nEHandle, int nMode, void (*pfnCallback)(), float flParam); // src: client.dll:0x823c30
};
extern CWearableRenderRegistry g_WearableRenderRegistry; // src: client.dll:0x10bda30

struct CWearableHelpers {
    static void WearableRenderCallback();         // src: client.dll:0x08fbfc
};

static inline bool IsWearableRenderEnabled(const CRenderComponent* pRender) {
    if (!pRender || !pRender->m_bEnableRendering) {
        return false;
    }
    return (pRender->m_nSplitscreenFlags & 1u) != 0;
}

// client.dll:0x8e0b20 (75 B)
void C_EconWearable::OnDormantStateChanged(int nOldState, int nNewState) {
    if (nNewState && m_bParticleSystemsCreated) {
        ResetWearableEffect(0, true);
    }
    C_BaseAnimating::OnDormantStateChanged(nOldState, nNewState);
}

// client.dll:0x936410 (76 B)
void C_EconWearable::ClientThink() {
    if (!IsWearableRenderHidden()) {
        g_WearableRenderRegistry.RegisterHandle(GetEntityHandle().m_Index, 0, &CWearableHelpers::WearableRenderCallback, -1.0f);
    }
}

// client.dll:0x9358b0 (98 B)
void C_EconWearable::SetWearableModel(WearableModelArg_t arg1, WearableModelArg_t arg2) {
    BaseSetModel(arg1, arg2);
    m_iEFlags &= ~0x40000;
    if (GetCollisionProp()) {
        GetCollisionProp()->UpdatePartition();
    }
}

// client.dll:0x632560 (129 B)
void C_EconWearable::UnEquip(C_BaseEntity* pOwner) {
    ResetWearableEffect(0, true);
    BaseReleaseModel();
    if (EntityFromHandle(m_hOwnerEntity)) {
        m_hOwnerEntity.m_Index = 0xffffffffu;
    }
    ReapplyProvision();
}

// client.dll:0x936380 (142 B)
void C_EconWearable::OnShadowEffectChanged() {
    bool bWasEnabled = IsWearableRenderEnabled(m_pRenderComponent);
    BasePostRenderUpdate();
    if (bWasEnabled != IsWearableRenderEnabled(m_pRenderComponent)) {
        g_WearableRenderRegistry.RegisterHandle(GetEntityHandle().m_Index, 0, &CWearableHelpers::WearableRenderCallback, -1293.0f);
    }
}

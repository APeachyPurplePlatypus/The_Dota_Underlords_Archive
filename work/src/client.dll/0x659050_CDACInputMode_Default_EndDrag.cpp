// src: RTTI .?AVCDACInputMode_Default@@ (called from its virtual functions 0x65aba0, 0x6598a0, 0x65b6f0);
//      str "BenchSlotDragSourceHovered", "BenchSlotDragDestinationHovered"
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_input_mode.h"
#include "source2/client_panorama_social_hud_handlers.h"

extern CDacWpParticleLink g_hInventoryDragEffect; // src: client.dll:0x1158ef8

// guess: names. The slot that has the class, -1 for none of them.
static inline void SetBenchDragSource(CDAC_UI_Hud* pHud, int nSlot) {
    for (int i = 0; i < pHud->m_vecBenchSlots.Count(); ++i)
        pHud->m_vecBenchSlots[i]->m_pPanel->SetHasClass("BenchSlotDragSourceHovered", i == nSlot);
}

static inline void SetBenchDragDestination(CDAC_UI_Hud* pHud, int nSlot) {
    for (int i = 0; i < pHud->m_vecBenchSlots.Count(); ++i)
        pHud->m_vecBenchSlots[i]->m_pPanel->SetHasClass("BenchSlotDragDestinationHovered", i == nSlot);
}

// client.dll:0x659050
void CDACInputMode_Default::StopDragEffects() {
    if (m_hEffect60.m_pOwner) {
        DacMapProp_StopParticle(m_hEffect60.m_pOwner, false, true, true, true);
        m_hEffect60.Reset();
    }
    if (m_hEffect80.m_pOwner) {
        DacMapProp_StopParticle(m_hEffect80.m_pOwner, false, true, true, true);
        m_hEffect80.Reset();
    }
    if (m_hEffectA0.m_pOwner) {
        DacMapProp_StopParticle(m_hEffectA0.m_pOwner, false, true, true, true);
        m_hEffectA0.Reset();
    }
}

// client.dll:0x6591c0
void CDACInputMode_Default::EndDrag() {
    if (g_hInventoryDragEffect.m_pOwner) {
        DacMapProp_StopParticle(g_hInventoryDragEffect.m_pOwner, false, true, true, true);
        g_hInventoryDragEffect.Reset();
    }
    if (C_DAC_NPC* pUnit = m_pDraggedUnit) {
        pUnit->m_bOverridePosition = false;
        pUnit->m_bOverrideBench = false;
        pUnit->m_bRestorePosition = true;
        m_pDraggedUnit = nullptr;
    }
    if (CDAC_UI_Hud* pHud = g_pDACUIHud) {
        SetBenchDragSource(pHud, -1);
        SetBenchDragDestination(pHud, -1);
    }
    StopRangeEffects();
}

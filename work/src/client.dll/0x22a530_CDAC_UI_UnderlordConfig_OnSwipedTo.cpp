// src: RTTI .?AVCDAC_UI_UnderlordConfig@@ (event "SwipedTo", registered by the constructor client.dll:0x229520);
//      str "TabSelected2", "UnderlordPageViewingUnderlord%d"
#define PANORAMA_GAME_INLINE_NEW
#include "include/w193_entity_lookup.h"
#include "source2/client_beam.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/client_panorama_panel_state_handlers.h"
#include "source2/client_ui_main.h"
#include "source2/tier1/fmtstr.h"

// client.dll:0x22a530
bool CDAC_UI_UnderlordConfig::OnSwipedTo() {
    const UnderlordID_t nUnderlordID = m_nUnderlordID;
    CDAC_UI_UnderlordScenePanel* pPortrait = g_pDACUIMain->m_pUnderlordPortrait;
    C_BaseEntity* pShownUnderlord = EntityFromHandle(pPortrait->m_hUnderlord);
    if (pShownUnderlord && !pPortrait->m_bField90) {
        auto* pParticles = static_cast<CBeamParticleProperty*>(static_cast<void*>(pShownUnderlord->m_Particles));
        pParticles->StopEmissionAndDestroyImmediately(nullptr);
        UTIL_Remove(EntityFromHandle(pPortrait->m_hUnderlord));
        pPortrait->m_hUnderlord = CBaseHandle();
    }
    pPortrait->m_bField88 = false;
    pPortrait->m_nUnderlordID = nUnderlordID;
    pPortrait->m_bLayoutTraversed = true;
    pPortrait->m_bField33 = true;
    pPortrait->m_nFieldBC = 0x6d7;

    SwitchClass("TabSelected", "TabSelected2");
    g_pDACUIMain->SwitchClass("UnderlordPageViewing", CFmtStr("UnderlordPageViewingUnderlord%d", m_nUnderlordID.m_Value));
    return true;
}

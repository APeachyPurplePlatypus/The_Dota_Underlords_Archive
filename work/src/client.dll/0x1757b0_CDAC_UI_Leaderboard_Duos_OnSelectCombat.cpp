// src: RTTI .?AVCDAC_UI_Leaderboard_Duos@@ (handler registered by the constructor client.dll:0x171d40); str "Viewing"
#include "source2/client_panorama_uievent_factories_ext.h"
#include "source2/client_ui_leaderboard_duos.h"

// client.dll:0x1757b0
bool CDAC_UI_Leaderboard_Duos::OnSelectCombat(panorama::CPanel2D* pCombat, PlayerSlot_t playerSlot) {
    if (m_pViewedCombat)
        m_pViewedCombat->m_pPanel->SetHasClass("Viewing", false);
    pCombat->m_pPanel->SetHasClass("Viewing", true);
    m_pViewedCombat = pCombat;
    panorama::UIEngine()->DispatchEventAsync(0.0f, CreateUIEvent_DACSpectatePlayer(this, playerSlot));
    return true;
}

// src: RTTI .?AVCDAC_UI_Popup_RankUp@@ (handler registered at client.dll:0x1cdc90 for "DACRankPopupTriggerParticle")
#include "source2/client_ui_particle_scene_panel.h"
#include "source2/client_ui_popup_rank_up.h"

// client.dll:0x1cdb10
bool CDAC_UI_Popup_RankUp::OnTriggerParticle(const char* pszPanelID) {
    panorama::IUIPanel* pPanel = m_pPanel->FindChildTraverse(pszPanelID);
    if (pPanel) {
        CDAC_UI_ParticleScenePanel* pScenePanel = static_cast<CDAC_UI_ParticleScenePanel*>(pPanel->ClientPtr());
        if (pScenePanel)
            pScenePanel->StartParticles();
    }
    return true;
}

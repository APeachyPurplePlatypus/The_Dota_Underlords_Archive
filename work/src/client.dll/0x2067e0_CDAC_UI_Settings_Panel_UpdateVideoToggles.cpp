// src: RTTI .?AVCDAC_UI_Settings_Panel@@ (called by its handlers client.dll:0x207070, 0x208890, 0x2082a0); str "r_grass_quality",
//      "r_dota_normal_maps", "setting.mat_vsync", "setting.fullscreen_min_on_focus_loss"
#include "source2/client_ui_settings_panel.h"
#include "source2/interfaces/irenderdevicemgr.h"
#include "source2/tier1/keyvalues.h"

// client.dll:0x2067e0 (384 B)
void CDAC_UI_Settings_Panel::UpdateVideoToggles() {
    static ConVarRef r_grass_quality("r_grass_quality");
    static ConVarRef r_dota_normal_maps("r_dota_normal_maps");

    KeyValues* pVideoSettings = g_pRenderDeviceMgr->GetVideoSettings();
    const bool bVSync = pVideoSettings->GetInt("setting.mat_vsync") != 0;
    m_pVSyncToggle->SetSelected(bVSync);
    m_pGrassToggle->SetSelected(r_grass_quality.GetBool());
    m_pNormalMapToggle->SetSelected(r_dota_normal_maps.GetBool());
    const bool bMinimizeOnFocusLoss = pVideoSettings->GetInt("setting.fullscreen_min_on_focus_loss", 1) != 0;
    m_pFullscreenFocusBehaviorButton->SetSelected(bMinimizeOnFocusLoss);
    UpdateLowViolence();
    UpdateVideoControls(m_pAdvancedVideo);
}

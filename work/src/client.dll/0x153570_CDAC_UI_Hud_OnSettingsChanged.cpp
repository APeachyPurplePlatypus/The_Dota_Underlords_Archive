// src: RTTI .?AVCDAC_UI_Hud@@ (handler of the event "DACSettingsChanged", registered by its constructor client.dll:0x14e700); str
//      "LowVisualQuality"
#include "source2/client_entities.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/tier1/convar.h"

extern ConVar r_dashboard_render_quality; // src: str "r_dashboard_render_quality", client.dll:0x114c990

// client.dll:0x153570 (143 B)
bool CDAC_UI_Hud::OnSettingsChanged() {
    CDACCameraManager* pCameraManager = GetDACCameraManager(-1);
    for (int i = 0; i < pCameraManager->m_Views.Count(); ++i) {
        if (CDACCameraView* pView = pCameraManager->m_Views[i])
            pView->OnLayoutChanged(); // slot 5, also called by 0x1534f0
    }
    m_pPanel->SetHasClass("LowVisualQuality", r_dashboard_render_quality.GetInt() == 0);
    return true;
}

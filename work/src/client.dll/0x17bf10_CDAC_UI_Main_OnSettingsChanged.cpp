// src: RTTI .?AVCDAC_UI_Main@@ (event handler registered in client.dll:0x178ed0 for "DACSettingsChanged");
//      str "LowVisualQuality", "r_dashboard_render_quality", "DACSettingsChanged"
#include "source2/client_ui_main.h"
#include "source2/tier1/convar.h"

extern ConVar r_dashboard_render_quality; // src: str "r_dashboard_render_quality", client.dll:0x114c990

// src: guess - CDAC_UI_Main::OnSettingsChanged (client.dll:0x17bf10)
bool CDAC_UI_Main_OnSettingsChanged(CDAC_UI_Main* pMain) {
    pMain->m_pPanel->SetHasClass("LowVisualQuality", r_dashboard_render_quality.GetInt() == 0);
    return true;
}

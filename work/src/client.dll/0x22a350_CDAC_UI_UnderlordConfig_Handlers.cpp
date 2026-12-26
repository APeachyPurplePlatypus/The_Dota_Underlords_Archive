// src: RTTI .?AVCDAC_UI_UnderlordConfig@@ (client.dll): event handlers registered by the constructor client.dll:0x229520;
//      str "ShowTalentBrowser".
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_panorama_panel_state_handlers.h"

// client.dll:0x22a350; event "DACUnderlordConfigBrowseTalents"
bool CDAC_UI_UnderlordConfig::OnUnderlordConfigBrowseTalents() {
    m_pTalentBrowser->AddClass("ShowTalentBrowser");
    return true;
}

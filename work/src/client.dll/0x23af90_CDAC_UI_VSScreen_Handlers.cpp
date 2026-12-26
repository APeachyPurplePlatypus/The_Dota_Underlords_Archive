// src: RTTI .?AVCDAC_UI_VSScreen@@ (client.dll): event handlers registered by the constructor client.dll:0x23ac70.
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"

// src: client.dll:0x23a5c0 (event "DACHideVSScreen", no arguments)
panorama::IUIEvent* CreateUIEvent_DACHideVSScreen(panorama::IUIPanelClient* pPanel);

// client.dll:0x23af90; event "DACClosePopOvers"
bool CDAC_UI_VSScreen::OnClosePopOvers() {
    if (m_bShowing)
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACHideVSScreen(this));
    return true;
}

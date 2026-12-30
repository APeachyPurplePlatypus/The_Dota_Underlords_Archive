// src: RTTI .?AVCDAC_UI_VSScreen@@, str "DACHideVSScreen" registered by client.dll:0x23ac70
#include "source2/client_ui_vs_screen.h"
#include "source2/client_dac_input.h"

// client.dll:0x23aec0
bool CDAC_UI_VSScreen::OnHideVSScreen() {
    constexpr int kVSScreenOverlay = 0;
    m_pPanel->RemoveClass("AnimateInAndOut");
    m_pPanel->ApplyStyles(true);
    m_pPanel->RemoveClass("Display");
    g_DACInput.m_vecOverlays.FindAndRemove(kVSScreenOverlay);
    m_bShowing = false;
    return true;
}

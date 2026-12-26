// src: RTTI .?AVCDAC_UI_Popup_Battlepass_S1_Intro@@ (handler registered by the constructor client.dll:0x1b2d90)
#include "source2/client_ui_popup_battlepass_s1_intro.h"

// client.dll:0x1b2f50
bool CDAC_UI_Popup_Battlepass_S1_Intro::OnPageSelectIncrement(int nDelta) {
    m_nSelectedPage += m_pCarouselContent->m_pPanel->GetChildCount() + nDelta;
    m_nSelectedPage %= m_pCarouselContent->m_pPanel->GetChildCount();
    UpdateSelectedPage();
    return true;
}

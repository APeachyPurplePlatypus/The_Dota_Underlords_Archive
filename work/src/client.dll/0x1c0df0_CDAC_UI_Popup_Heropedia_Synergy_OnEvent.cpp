// src: RTTI .?AVCDAC_UI_Popup_Heropedia_Synergy@@, vtable slot 8 (client.dll:0xd3c038 + 0x40)
#include "source2/client_ui_popup_heropedia_synergy.h"

// src: public Source SDK inputsystem/ButtonCode.h
enum ButtonCode_t { KEY_ESCAPE = 70, KEY_LEFT = 89, KEY_RIGHT = 91 };

// client.dll:0x1c0df0
bool CDAC_UI_Popup_Heropedia_Synergy::OnKeyDown(const panorama::KeyData_t& code) {
    if (code.m_nKeyCode == KEY_ESCAPE) {
        ClosePopup(nullptr);
        return true;
    }
    if (code.m_nKeyCode == KEY_RIGHT) {
        SelectSynergy(m_nNextSynergyID);
        return true;
    }
    if (code.m_nKeyCode == KEY_LEFT) {
        SelectSynergy(m_nPreviousSynergyID);
        return true;
    }
    return false;
}

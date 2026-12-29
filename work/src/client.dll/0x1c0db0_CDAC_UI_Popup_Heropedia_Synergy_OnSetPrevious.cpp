// src: client.dll:0x1c0db0, CDAC_UI_Popup_Heropedia_Synergy::OnSetPrevious (non-virtual, 19 B)
#include "source2/client_ui_popup_heropedia_synergy.h"

// client.dll:0x1c0db0
bool CDAC_UI_Popup_Heropedia_Synergy::OnSetPrevious() {
    SelectSynergy(m_nPreviousSynergyID);
    return true;
}

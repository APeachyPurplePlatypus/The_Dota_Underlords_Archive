// src: client.dll:0x1c0dd0 (19 B, non-virtual), RTTI .?AVCDAC_UI_Popup_Heropedia_Synergy@@
#include "source2/client_ui_popup_heropedia_synergy.h"

// client.dll:0x1c0dd0
bool CDAC_UI_Popup_Heropedia_Synergy::OnSetNext() {
    SelectSynergy(m_nNextSynergyID);
    return true;
}

// src: event "DACSelectedPlayerChanged" registered by the constructor client.dll:0xf02c0
#include "source2/client_dac_hud_item_display.h"

// client.dll:0xf1850
bool CDAC_HUD_ItemDisplay::OnSelectedPlayerChanged() {
    for (int i = m_vecEntriesB.Count() - 1; i >= 0; i--) {
        delete m_vecEntriesB[i].m_pPanel;
        m_vecEntriesB.Remove(i);
    }
    return true;
}

// src: RTTI (.?AVCDAC_UI_SwipePanel@@ in client.dll:0x21a870, 0x21a890)
// Reconstructed CDAC_UI_SwipePanel::NextPage and PrevPage.

#include "../../include/source2/client_dac_ui_swipe_panel.h"

bool CDAC_UI_SwipePanel::NextPage() {
    SetActivePage(m_nCurrentPage + 1, false);
    return true;
}

bool CDAC_UI_SwipePanel::PrevPage() {
    SetActivePage(m_nCurrentPage - 1, false);
    return true;
}

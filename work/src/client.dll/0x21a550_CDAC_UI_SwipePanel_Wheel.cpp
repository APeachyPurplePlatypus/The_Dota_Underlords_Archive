// client.dll:0x21a550: CDAC_UI_SwipePanel, vtable slot 18 (RTTI .?AVCDAC_UI_SwipePanel@@)
#include "source2/client_dac_ui_swipe_panel.h"

bool CDAC_UI_SwipePanel::OnMouseWheel(const panorama::MouseData_t& code) {
    if (!m_bMouseWheel) {
        return false;
    }
    if (code.m_nDelta > 0) {
        SetActivePage(m_nCurrentPage + 1, false);
    } else {
        SetActivePage(m_nCurrentPage - 1, false);
    }
    return true;
}

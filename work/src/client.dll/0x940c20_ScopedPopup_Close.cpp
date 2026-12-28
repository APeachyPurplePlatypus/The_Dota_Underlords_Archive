// src: called by ~CFriendRequestHandler (client.dll:0x1806d0) for its member at +0x18
#include "source2/client_ui_active_popup_manager.h"
#include "source2/client_ui_close_popup.h"

// client.dll:0x940c20 (519 B)
void ScopedPopup_t::Close() {
    if (CUI_Popup* pPopup = m_hPopup.Get()) {
        ClosePopupOfManager(GetActivePopupManager(), pPopup, m_bDeleteAtOnce);
        m_hPopup.m_Handle = g_InvalidPanelHandle;
    }
}

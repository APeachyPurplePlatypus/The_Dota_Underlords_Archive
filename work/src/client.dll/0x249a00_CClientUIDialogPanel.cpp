// src: RTTI (.?AVCClientUIDialogPanel@@ in client.dll:0x249a00)
// Reconstructed CClientUIDialogPanel::~CClientUIDialogPanel.

#include "../../include/source2/client_ui_dialog_panel.h"

CClientUIDialogPanel::~CClientUIDialogPanel() {
    if (m_bActive) {
        m_bActive = false;
        if (m_bModal) {
            (&g_ClientUIDialogModalMgr)->SetModalActive(false);
        }
        if (m_pResource) {
            m_pResource->Release();
            m_pResource = nullptr;
        }
    }
}

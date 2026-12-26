// src: RTTI .?AVCClientUIDialogPanel@@ (client.dll): event handlers registered by the constructor client.dll:0x249900.
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_ui_dialog_panel.h"

// client.dll:0x249a80; event "ClientUI_CloseDialog"
bool CClientUIDialogPanel::OnCloseDialog() {
    if (m_bActive) {
        m_bActive = false;
        if (m_bModal)
            (&g_ClientUIDialogModalMgr)->SetModalActive(false);
        if (m_pResource) {
            m_pResource->Release();
            m_pResource = nullptr;
        }
    }
    return true;
}

// client.dll:0x249ad0; event "ClientUI_FireOutput"
bool CClientUIDialogPanel::OnFireOutput(const char* pchOutput) {
    if (m_bActive && m_pResource)
        m_pResource->FireOutput(pchOutput, "");
    return true;
}

// client.dll:0x249b00; event "ClientUI_FireOutputStr"
bool CClientUIDialogPanel::OnFireOutputStr(const char* pchOutput, const char* pchValue) {
    if (m_bActive && m_pResource)
        m_pResource->FireOutput(pchOutput, pchValue);
    return true;
}

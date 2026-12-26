// src: RTTI (.?AVCUI_PopupManager@@ in client.dll:0x942b90, 0x943550)
// Reconstructed Source 2 CUI_PopupManager methods (RefreshPopups, GetRestoreFocusPanel).

#include "../../include/source2/client_ui_popup_manager.h"

// client.dll:0x942b90 (48 B)
void CUI_PopupManager::RefreshPopups() {
    if (m_pPopupList && m_pActivePopup && !m_bInUpdate) {
        m_bInUpdate = true;
        UpdatePopupsInternal();
        m_bInUpdate = false;
    }
}

// client.dll:0x943550 (211 B)
panorama::IUIPanel* CUI_PopupManager::GetRestoreFocusPanel() {
    if (m_hRestore != g_InvalidPanelHandle && g_pUIEngine) {
        panorama::IUIPanel* pPanel = g_pUIEngine->GetPanelPtr(m_hRestore);
        if (pPanel) {
            panorama::IUIPanelClient* pClient = pPanel->ClientPtr();
            if (pClient) {
                return pClient->UIPanel();
            }
        } else {
            m_hRestore = g_InvalidPanelHandle;
        }
    }

    panorama::IUIPanel* pParent = m_pPanel->GetParent();
    if (pParent && pParent->ClientPtr()) {
        panorama::IUIPanel* pParent2 = m_pPanel->GetParent();
        panorama::CPanel2D* pClient2 = pParent2 ? static_cast<panorama::CPanel2D*>(pParent2->ClientPtr()) : nullptr;
        return pClient2->m_pPanel;
    }
    return nullptr;
}

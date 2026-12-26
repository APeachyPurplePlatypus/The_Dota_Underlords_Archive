// src: RTTI .?AVCUI_Popup@@ (registered at client.dll:0x1c40d5); CUI_PopupManager::RemovePopup + CPanel2D::DeleteAsync
#include "source2/client_ui_popup.h"
#include "source2/client_ui_popup_manager.h"

// src: guess - CUI_Popup::OnClosePopup (client.dll:0x1d32c0)
bool CUI_Popup_OnClosePopup(CUI_Popup* pPopup) {
    CUI_PopupManager* pManager = static_cast<CUI_PopupManager*>(pPopup->m_pPopupContext);
    if (pManager)
        pManager->RemovePopup(pPopup, 0.0f);
    else
        pPopup->DeleteAsync(0.0f);
    return true;
}

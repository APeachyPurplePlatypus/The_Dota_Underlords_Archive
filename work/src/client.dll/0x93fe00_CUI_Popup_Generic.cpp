// src: RTTI (.?AVCUI_Popup_Generic@@ in client.dll:0x93fe00)
// Reconstructed CUI_Popup_Generic::EnsureInitialized.

#include "../../include/source2/client_ui_popup_generic.h"

void CUI_Popup_Generic::EnsureInitialized() {
    if (!m_bInitialized) {
        const char* pszLayout = GetLayoutFile();
        m_pPanelOps->LoadLayout(pszLayout, false, false);
        if (g_pPopupGenericUIEngine) {
            panorama::CUtlAbstractDelegate del;
            del.m_pObject = this;
            del.m_pfnMethod = static_cast<void*>(&PopupGeneric_OnCancelHandler);
            g_pPopupGenericUIEngine->RegisterEventHandler(g_PopupGenericCancelEvent, this, del);
        }
        m_bInitialized = true;
    }
}

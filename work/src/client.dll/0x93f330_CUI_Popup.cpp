// src: RTTI .?AVCUI_Popup@@ (vtable client.dll:0xebc380)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_popup.h"
#include "source2/client_ui_popup_manager.h"

const float k_flPopupDeleteDelay = 0.5f; // guess: name

// client.dll:0x93f330 (241 B)
CUI_Popup::~CUI_Popup() {
    m_vecEvents.PurgeAndDeleteElements();
}

// client.dll:0x93f850 (508 B). A modal popup keeps the events for the job that waits for it.
void CUI_Popup::ClosePopupWithEvents(const CUtlVector<panorama::IUIEvent*>& vecEvents) {
    if (!m_bPopupFlagA) {
        for (panorama::IUIEvent* pEvent : vecEvents)
            panorama::UIEngine()->DispatchEvent(pEvent);
        if (CUI_PopupManager* pManager = static_cast<CUI_PopupManager*>(m_pPopupContext))
            pManager->RemovePopup(this, k_flPopupDeleteDelay);
        else
            DeleteAsync(k_flPopupDeleteDelay);
        return;
    }
    m_vecEvents.PurgeAndDeleteElements();
    m_vecEvents.AddVectorToTail(vecEvents);
    m_bPopupFlagB = true;
}

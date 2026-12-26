// src: movie player event (symbol client.dll:0x104cd80) registered by the constructor client.dll:0x1c8f90
#include "source2/client_ui_popup_movie.h"
#include "source2/client_ui_popup_manager.h"

const float k_flPopupFadeTime = 0.5f; // guess: name

// client.dll:0x1c9100
bool CDAC_UI_Popup_Movie::OnMovieStopped(const panorama::CPanelPtr<panorama::IUIPanel>&) {
    if (CUI_PopupManager* pManager = static_cast<CUI_PopupManager*>(m_pPopupContext))
        pManager->RemovePopup(this, k_flPopupFadeTime);
    else
        DeleteAsync(k_flPopupFadeTime);
    if (m_pStopEvent) {
        panorama::UIEngine()->DispatchEvent(m_pStopEvent);
        m_pStopEvent = nullptr;
    }
    return true;
}

#include "source2/client_ui_popup_manager.h"
#include "source2/client_ui_popup.h"
#include "source2/panorama/lazy_symbol.h"

extern panorama::CLazyPanoramaSymbol g_symHidden; // src: str "Hidden" at client.dll:0x60d90

// src: guess - PopupEnableButtons handler registered in CUI_PopupManager's constructor.
bool CUI_PopupManager::OnPopupEnableButtons()
{
    for (int i = GetChildCount() - 1; i >= 0; --i) {
        auto* popup = dynamic_cast<CUI_Popup*>(GetChild(i));
        if (!popup)
            continue;

        const auto* context = popup->m_pPopupContext;
        if (!context || popup->GetParentClient() != context)
            continue;
        if (popup->m_pPanel->HasClass(g_symHidden.Get()))
            continue;

        auto* buttons = popup->FindChildInLayoutFile("ButtonContainer");
        for (int j = 0; j < buttons->GetChildCount(); ++j)
            buttons->GetChild(j)->m_pPanel->SetEnabled(true);
    }
    return true;
}

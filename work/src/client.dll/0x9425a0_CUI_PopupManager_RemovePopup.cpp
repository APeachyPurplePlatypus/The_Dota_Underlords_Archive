// src: RTTI (.?AVCUI_PopupManager@@, .?AVCUI_Popup@@); str "HaveActivePopups", "onpopupsdismissed",
//      "UIPopupManagerVisibilityChanged"; vtable slot 79 (+0x278) of CUI_PopupManager (client.dll:0x9425a0).
// CUI_PopupManager::RemovePopup(CUI_Popup* pPopup, float flDeleteDelay)

#include "source2/client_ui_close_popup.h"
#include "source2/panorama/dispatch_event.h"

// src: str "UIPopupManagerVisibilityChanged" (event type client.dll:0x10c9c14, MakeEvent client.dll:0x93f000)
class UIPopupManagerVisibilityChanged {
public:
    static panorama::CPanoramaSymbol s_symEvent; // src: client.dll:0x10c9c14

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool bVisible); // src: client.dll:0x93f000
};

// client.dll:0x9425a0 (chained, 637 B)
void CUI_PopupManager::RemovePopup(CUI_Popup* pPopup, float flDeleteDelay)
{
    static panorama::CPanoramaSymbol symHaveActivePopups("HaveActivePopups");

    pPopup->AddClass(g_symHidden.Get());
    pPopup->m_pPanel->SetEnabled(false);
    pPopup->Unk_80();
    pPopup->m_pPopupContext = nullptr;
    UpdatePopupsInternal();

    if (pPopup->m_pPanel->BHasKeyFocus() || pPopup->m_pPanel->BHasDescendantKeyFocus()) {
        bool bFocusedPopup = false;
        for (int i = GetChildCount() - 1; i >= 0; --i) {
            CUI_Popup* pChildPopup = dynamic_cast<CUI_Popup*>(GetChild(i));
            if (pChildPopup && !pChildPopup->m_pPanel->HasClass(g_symHidden.Get())) {
                pChildPopup->m_pPanel->SetFocus();
                bFocusedPopup = true;
                break;
            }
        }
        if (!bFocusedPopup) {
            DispatchPanelEvent(panorama::CPanoramaSymbol("onpopupsdismissed"));
            panorama::DispatchEvent(UIPopupManagerVisibilityChanged(), this, false);
            RemoveClass(symHaveActivePopups);
        }
    }

    pPopup->DeleteAsync(flDeleteDelay);
}

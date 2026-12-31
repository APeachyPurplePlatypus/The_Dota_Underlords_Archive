#include "source2/client_ui_popup_manager.h"
#include "source2/client_ui_popup.h"
#include "source2/client_ui_popup_blur_event.h"
#include "source2/panorama/lazy_symbol.h"

extern panorama::CLazyPanoramaSymbol g_symHidden; // src: str "Hidden", client.dll:0x1161368

// src: str "DimBackground" and "BlurBackground" assigned by client.dll:0x941840.
static panorama::CPanel2D* DimBackground(CUI_PopupManager& manager) {
    return static_cast<panorama::CPanel2D*>(manager.m_pActivePopup);
}

static panorama::CPanel2D* BlurBackground(CUI_PopupManager& manager) {
    return static_cast<panorama::CPanel2D*>(manager.m_pPopupList);
}

static void DispatchBackgroundBlur(CUI_PopupManager* manager, bool enabled) {
    const auto& eventType = reinterpret_cast<const panorama::CPanoramaSymbol&>(SetPopupBackgroundBlur::s_EventType);
    if (panorama::UIEngine()->AnyHandlerRegisteredForEvent(eventType))
        panorama::UIEngine()->DispatchEvent(SetPopupBackgroundBlur::MakeEvent(manager, enabled));
}

// src: guess - client.dll:0x942820, called by AddPopup and RemovePopup.
void CUI_PopupManager::UpdatePopupsInternal() {
    constexpr int dimState = 1;
    constexpr int blurState = 2;
    bool hasDim = false;
    bool hasBlur = false;
    for (int i = GetChildCount() - 1; i >= 0; --i) {
        auto* popup = dynamic_cast<CUI_Popup*>(GetChild(i));
        if (!popup)
            continue;

        const auto hidden = g_symHidden.Get();
        if (popup->m_pPanel->HasClass(hidden))
            continue;

        const int state = popup->m_nPopupState;
        if (!hasDim && state == dimState) {
            MoveChildAfter(DimBackground(*this), popup);
            DimBackground(*this)->RemoveClass(g_symHidden.Get());
            DimBackground(*this)->m_pPanel->SetHitTest(true);
            hasDim = true;
        } else if (!hasBlur && state == blurState) {
            MoveChildAfter(BlurBackground(*this), popup);
            BlurBackground(*this)->RemoveClass(g_symHidden.Get());
            BlurBackground(*this)->m_pPanel->SetHitTest(true);
            BlurBackground(*this)->m_pPanel->SetEnabled(true);
            DispatchBackgroundBlur(this, true);
            hasBlur = true;
        }
        if (hasDim && hasBlur)
            break;
    }

    if (!hasDim) {
        DimBackground(*this)->AddClass(g_symHidden.Get());
        DimBackground(*this)->m_pPanel->SetHitTest(false);
    }
    if (!hasBlur) {
        BlurBackground(*this)->AddClass(g_symHidden.Get());
        BlurBackground(*this)->m_pPanel->SetHitTest(false);
        BlurBackground(*this)->m_pPanel->SetEnabled(false);
        DispatchBackgroundBlur(this, false);
    }
}

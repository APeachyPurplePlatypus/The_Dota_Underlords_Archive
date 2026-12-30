#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_popup_manager.h"
#include "source2/client_ui_popup.h"
#include "source2/client_ui_popup_visibility_event.h"
#include "source2/panorama/lazy_symbol.h"

extern panorama::CLazyPanoramaSymbol g_symHidden; // src: str "Hidden", client.dll:0x1161368
extern CUIEventType g_EventContextMenu; // src: str "DismissAllContextMenus", client.dll:0x104ce68

static panorama::IUIEvent* MakeDismissAllContextMenus(panorama::IUIPanelClient* target)
{
    return new panorama::CUIEvent0(g_EventContextMenu, target ? target->UIPanel() : nullptr);
}

static bool HasVisiblePopup(CUI_PopupManager* manager)
{
    for (int i = 0; i < manager->GetChildCount(); ++i) {
        const panorama::CPanoramaSymbol hidden = g_symHidden.Get();
        if (!manager->GetChild(i)->m_pPanel->HasClass(hidden))
            return true;
    }
    return false;
}

static void DispatchPopupEvent(CUI_Popup* popup, panorama::CPanoramaSymbol eventName)
{
    popup->m_pPanel->DispatchPanelEvent(eventName);
}

// src: guess - CUI_PopupManager::OnPopupShowAsync forwards the popup here.
void CUI_PopupManager::AddPopup(CUI_Popup* pPopup)
{
    static panorama::CPanoramaSymbol symHaveActivePopups("HaveActivePopups");

    const bool hadVisiblePopup = HasVisiblePopup(this);

    pPopup->m_pPopupContext = this;
    pPopup->SetParent(UIPanel());
    MoveChildBefore(pPopup, GetChild(GetChildCount() - 1));
    pPopup->RemoveClass(g_symHidden.Get());
    pPopup->m_pPanel->SetFocus();
    pPopup->Unk_79();
    DispatchPopupEvent(pPopup, "onpopupdisplayed");
    UpdatePopupsInternal();

    const auto& dismissMenus = reinterpret_cast<const panorama::CPanoramaSymbol&>(g_EventContextMenu);
    if (panorama::UIEngine()->AnyHandlerRegisteredForEvent(dismissMenus)) {
        panorama::UIEngine()->DispatchEvent(MakeDismissAllContextMenus(nullptr));
    }

    if (!hadVisiblePopup) {
        const auto& eventType = reinterpret_cast<const panorama::CPanoramaSymbol&>(UIPopupManagerVisibilityChanged::s_EventType);
        if (panorama::UIEngine()->AnyHandlerRegisteredForEvent(eventType)) {
            panorama::UIEngine()->DispatchEvent(UIPopupManagerVisibilityChanged::MakeEvent(this, true));
        }
        AddClass(symHaveActivePopups);
    }
}

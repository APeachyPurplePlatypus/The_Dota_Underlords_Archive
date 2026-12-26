// src: event "DACShowChatLineContextMenu" registered at client.dll:0x11a19b; str "ChatLineContextMenu"
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_context_menu_chat_line.h"
#include "source2/client_ui_context_menu_manager.h"

static inline panorama::CPanel2D* GetTargetPanel(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget) { // guess: name
    panorama::IUIPanel* pTarget = hTarget.Get();
    return pTarget ? static_cast<panorama::CPanel2D*>(pTarget->ClientPtr()) : nullptr;
}

// client.dll:0x11a4f0
bool CDAC_UI_ContextMenuManager::OnShowChatLineContextMenu(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget) {
    if (!CanShowContextMenu(hTarget))
        return false;
    CDAC_UI_ContextMenu_ChatLine* pMenu = new CDAC_UI_ContextMenu_ChatLine(this, GetTargetPanel(hTarget));
    if (!pMenu->FillOptions()) {
        delete pMenu;
        return false;
    }
    pMenu->SetTarget(hTarget);
    pMenu->m_pPanel->SetVisible(true);
    return true;
}

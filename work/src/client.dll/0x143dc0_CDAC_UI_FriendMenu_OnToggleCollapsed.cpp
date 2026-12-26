// src: RTTI .?AVCDAC_UI_FriendMenu@@ (handler registered by the constructor client.dll:0x1435b0); str "Collapsed"
#include "source2/client_ui_friend_menu.h"

// client.dll:0x143dc0
bool CDAC_UI_FriendMenu::OnToggleCollapsed(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel) {
    panorama::CPanel2D* pClient = static_cast<panorama::CPanel2D*>(pPanel.Get()->ClientPtr());
    if (pClient) {
        panorama::CPanel2D* pCategory = pClient->GetParentClient()->GetParentClient();
        if (pCategory)
            pCategory->m_pPanel->ToggleClass("Collapsed");
    }
    return true;
}

// src: RTTI .?AVCDAC_UI_Hud@@ (handler registered by its constructor client.dll:0x14e700); str "ShowChat"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama/iuiwindow.h"
#include "source2/panorama_event_parse.h"

// src: 0x130ad0_DACSendPlayerCustomChatLine_MakeEvent.cpp
class DACSendPlayerCustomChatLine {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, const char* a0); // src: client.dll:0x130ad0
};

// client.dll:0x160f60 (192 B)
bool CDAC_UI_Hud::OnChatTextSubmitted() {
    panorama::CTextEntry* pChatEntry = static_cast<panorama::CTextEntry*>(m_pChat);
    const char* pszText = pChatEntry->GetText();
    m_pPanel->RemoveClass("ShowChat");
    m_pPanel->GetParentWindow()->UIWindowInput()->SetKeyFocusPanel(nullptr, false, true);
    if (pszText && *pszText) {
        panorama::UIEngine()->DispatchEvent(DACSendPlayerCustomChatLine::MakeEvent(this, pszText));
        static_cast<panorama::CTextEntry*>(m_pChat)->SetText("");
    }
    return true;
}

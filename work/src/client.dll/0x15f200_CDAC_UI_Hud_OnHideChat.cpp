// src: RTTI .?AVCDAC_UI_Hud@@ (handler registered by ctor client.dll:0x14e700 at 0x14ed21); str "ShowChat"
#include "source2/client_panorama_social_hud_handlers.h"

// src: guess - CDAC_UI_Hud::OnHideChat (client.dll:0x15f200)
bool CDAC_UI_Hud_OnHideChat(CDAC_UI_Hud* pHud) {
    if (pHud->m_pChat)
        static_cast<panorama::CTextEntry*>(pHud->m_pChat)->SetText("");
    pHud->m_pPanel->RemoveClass("ShowChat");
    return true;
}

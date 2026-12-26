// src: RTTI .?AVCDAC_UI_Popup_FriendCode@@ (handler registered by the constructor client.dll:0x1b44c0); str "CodeCopied"
#include "source2/client_dac_short_code.h"
#include "source2/client_ui_popup_friend_code.h"

extern "C" __declspec(dllimport) void Plat_SetClipboardText(const char* pszText); // src: imp:tier0.dll!Plat_SetClipboardText

// client.dll:0x1b4880
bool CDAC_UI_Popup_FriendCode::OnCopyCode() {
    if (m_eState == 2) {
        m_pPanel->AddClass("CodeCopied");
        Plat_SetClipboardText(ShortCodeToString(m_ulFriendCode, k_nFriendCodeLength).Get());
    }
    return true;
}

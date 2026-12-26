// src: RTTI (.?AVCDAC_UI_Popup_FriendCode@@ in client.dll, ctor 0x1b44c0, handler registered at 0x1b462e)
//      str "code", "expireDate", "usesLeft" (client.dll:0x1b505d..0x1b5092)
//      client.dll:0x1b4b10 (35 B) - CDAC_UI_Popup_FriendCode::OnFriendCodeGenerated

#include <stddef.h>
#include <stdint.h>
#include "source2/client_ui_popup_friend_code.h"

class CDAC_UI_Popup_FriendCodeEx : public CDAC_UI_Popup_FriendCode {
public:
    void UpdateDisplay(); // src: client.dll:0x1b4fa0; guess: name

    uint32_t m_unExpireDate; // +0x78 str "expireDate" (client.dll:0x1b507b)
    int32_t m_nUsesLeft;     // +0x7c str "usesLeft" (client.dll:0x1b508e)
};
static_assert(offsetof(CDAC_UI_Popup_FriendCodeEx, m_unExpireDate) == 0x78, "m_unExpireDate offset");
static_assert(offsetof(CDAC_UI_Popup_FriendCodeEx, m_nUsesLeft) == 0x7c, "m_nUsesLeft offset");

// src: guess - CDAC_UI_Popup_FriendCode::OnFriendCodeGenerated (client.dll:0x1b4b10)
bool CDAC_UI_Popup_FriendCode_OnFriendCodeGenerated(
    CDAC_UI_Popup_FriendCodeEx* pSelf,
    uint64_t ulFriendCode,
    uint32_t unExpireDate,
    int32_t nUsesLeft) {
    pSelf->m_eState = 2;
    pSelf->m_ulFriendCode = ulFriendCode;
    pSelf->m_unExpireDate = unExpireDate;
    pSelf->m_nUsesLeft = nUsesLeft;
    pSelf->UpdateDisplay();
    return true;
}

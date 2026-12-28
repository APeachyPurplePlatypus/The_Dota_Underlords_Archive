// src: RTTI (.?AVCDAC_UI_UserName@@ in client.dll:0x239e70, 0x239ec0)
//      str "SteamID" @ 0xd55d28
// Reconstructed CDAC_UI_UserName::FireGameEvent and SetPropertyForward.

#include "source2/client_ui_user_name.h"

void CDAC_UI_UserName::FireGameEvent(IGameEvent* pEvent) {
    if (pEvent->GetID() == m_nWatchedEventID) {
        if (pEvent->GetUint64("SteamID", 0) == m_steamID.ConvertToUint64()) {
            RefreshNameDisplay();
        }
    }
}

void CDAC_UI_UserName::SetPropertyForward(CUserNamePanoramaSymbol sym, const char* pszVal) {
    UserName_BaseSetProperty(this, sym, pszVal);
}

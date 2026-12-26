// src: RTTI CDAC_UI_FriendMenu, client.dll:0x143fa0, CPanel2D slot 26
// src: str - friend menu layout attributes control which parties appear.
#include "source2/client_ui_friend_menu.h"

bool CDAC_UI_FriendMenu::BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) {
    static const panorama::CPanoramaSymbol s_symShowLobbies("showLobbies");
    static const panorama::CPanoramaSymbol s_symShowBroadcastingParties("showBroadcastingParties");
    static const panorama::CPanoramaSymbol s_symShowAsRegular("showBroadcastingPartiesAsRegularParties");

    if (symName == s_symShowLobbies) {
        m_bShowLobbies = V_stricmp_fast(pchValue, "true") == 0;
        return true;
    }
    if (symName == s_symShowBroadcastingParties) {
        m_bShowBroadcastingParties = V_stricmp_fast(pchValue, "true") == 0;
        return true;
    }
    if (symName == s_symShowAsRegular) {
        m_bShowBroadcastingPartiesAsRegularParties = V_stricmp_fast(pchValue, "true") == 0;
        return true;
    }
    return panorama::CPanel2D::BSetProperty(symName, pchValue);
}

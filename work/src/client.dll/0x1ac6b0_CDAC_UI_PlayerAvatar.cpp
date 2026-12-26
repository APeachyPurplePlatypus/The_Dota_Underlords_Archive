// src: RTTI (.?AVCDAC_UI_PlayerAvatar@@ in client.dll:0x1ac6b0)
// Reconstructed CDAC_UI_PlayerAvatar::BSetProperty.

#include "../../include/source2/client_dac_ui_player_avatar.h"

bool CDAC_UI_PlayerAvatar::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    (void)pszValue;
    static panorama::CPanoramaSymbol s_symHideBackground("hideBackground");
    static panorama::CPanoramaSymbol s_symFullSize("fullSize");

    if (symName.m_nId == s_symHideBackground.m_nId) {
        m_bHideBackground = true;
        return true;
    }
    symName.m_nId = s_symFullSize.m_nId;
    if (s_symFullSize.m_nId != 0) {
        m_bFullSize = true;
    }
    return true;
}

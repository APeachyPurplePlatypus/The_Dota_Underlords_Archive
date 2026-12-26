// src: RTTI (.?AVCDAC_UI_Scoreboard@@ in client.dll:0x1f5cb0)
// Reconstructed CDAC_UI_Scoreboard::BSetProperty.

#include "../../include/source2/client_dac_ui_scoreboard.h"

bool CDAC_UI_Scoreboard::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symPostGame("postgame");

    if (symName.m_nId == s_symPostGame.m_nId) {
        m_bPostGame = (strcmp(pszValue, "true") == 0);
    }
    return true;
}

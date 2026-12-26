// src: RTTI (.?AVCDAC_UI_NonoGram_Puzzle@@ in client.dll:0x197440)
// Reconstructed CDAC_UI_NonoGram_Puzzle::BSetProperty.

#include "../../include/source2/client_dac_ui_nonogram_puzzle.h"

bool CDAC_UI_NonoGram_Puzzle::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symChallengeID("challengeID");

    if (symName.m_nId == s_symChallengeID.m_nId) {
        uint16_t nId = static_cast<uint16_t>(V_atoi(pszValue));
        m_nChallengeID = nId;
        LoadChallenge(nId);
    }
    return true;
}

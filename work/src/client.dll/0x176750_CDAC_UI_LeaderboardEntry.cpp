// src: RTTI (.?AVCDAC_UI_LeaderboardEntry@@ in client.dll:0x176750)
// Reconstructed CDAC_UI_LeaderboardEntry::BSetProperty.

#include "../../include/source2/client_dac_ui_leaderboard_entry.h"

bool CDAC_UI_LeaderboardEntry::BSetProperty(const panorama::CPanoramaSymbol& symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symShowNotifications("shownotifications");

    if (symName.m_nId == s_symShowNotifications.m_nId) {
        return Leaderboard_ParseBool(pszValue, &m_bShowNotifications);
    }
    return true;
}

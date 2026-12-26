// src: RTTI .?AVCDAC_DB_Page_PostGame@@ (event handler registered in client.dll:0xd7da0);
//      str "Page", "SeasonProgressPage"
#include "source2/client_dac_postgame.h"

// src: guess - CDAC_DB_Page_PostGame::OnShowSeasonProgress (client.dll:0x0d9070)
bool CDAC_DB_Page_PostGame_OnShowSeasonProgress(CDAC_DB_Page_PostGame* pPage) {
    pPage->m_bScoreboardShown = true;
    pPage->m_pPanel->SwitchClass("Page", "SeasonProgressPage");
    return true;
}

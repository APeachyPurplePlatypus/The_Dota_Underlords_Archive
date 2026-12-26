// src: RTTI .?AVCDAC_DB_Page_Profile@@ (client.dll): event handlers registered by the constructor client.dll:0xdde60;
//      str "MinimumPage", "MaximumPage", "ShowPostGameScoreboard".
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_db_page_profile.h"

// client.dll:0xdc130; event "DACPostGameScoreboardChangedPage"
bool CDAC_DB_Page_Profile::OnPostGameScoreboardChangedPage(bool bMinimumPage, bool bMaximumPage) {
    m_pPanel->SetHasClass("MinimumPage", bMinimumPage);
    m_pPanel->SetHasClass("MaximumPage", bMaximumPage);
    return true;
}

// client.dll:0xe0990; event "DACCloseMatchStats"
bool CDAC_DB_Page_Profile::OnCloseMatchStats() {
    m_pPanel->RemoveClass("ShowPostGameScoreboard");
    return true;
}

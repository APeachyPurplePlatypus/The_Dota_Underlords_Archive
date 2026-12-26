// src: RTTI .?AVCDAC_DB_Page_Profile@@ (client.dll): handler registered by the constructor client.dll:0xdde60;
//      str "ProgressSelected", "StatsSelected", "MiddlePanel".
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_db_page_profile.h"

// client.dll:0xe0000; event "DACProfileSelectTab": toggles between the two middle panels
bool CDAC_DB_Page_Profile::OnSelectTab() {
    if (m_pPanel->HasClass("ProgressSelected"))
        m_pPanel->SwitchClass("MiddlePanel", "StatsSelected");
    else if (m_pPanel->HasClass("StatsSelected"))
        m_pPanel->SwitchClass("MiddlePanel", "ProgressSelected");
    return true;
}

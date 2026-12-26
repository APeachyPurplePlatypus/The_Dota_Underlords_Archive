// src: RTTI .?AVCDAC_DB_Page_Heropedia_Heroes@@ (client.dll): event handlers registered by the constructor
//      client.dll:0xb6cd0; str "HeroesPanelSwitch", "ShowDropdown".
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_db_page_heropedia_heroes.h"

// client.dll:0xb7170; event "DACHeropediaShowHeroesByTierPage"
bool CDAC_DB_Page_Heropedia_Heroes::OnHeropediaShowHeroesByTierPage() {
    EnsurePopulated();
    m_nViewMode = 0;
    m_pPanel->SwitchClass("HeroesPanelSwitch", m_vecViewClasses[0]);
    static_cast<CDAC_DB_Page_Heropedia_Heroes_ByTier*>(m_pTierPage)->SetHeroList(GetHeroSortList());
    m_pPanel->RemoveClass("ShowDropdown");
    return true;
}

// client.dll:0xb71d0; event "DACHeropediaShowHeroesByNamePage"
bool CDAC_DB_Page_Heropedia_Heroes::OnHeropediaShowHeroesByNamePage() {
    EnsurePopulated();
    m_nViewMode = 1;
    m_pPanel->SwitchClass("HeroesPanelSwitch", m_vecViewClasses[1]);
    m_pNamePage->SetHeroList(GetHeroSortList());
    m_pPanel->RemoveClass("ShowDropdown");
    return true;
}

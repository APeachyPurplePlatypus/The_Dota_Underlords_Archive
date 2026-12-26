// src: RTTI .?AVCDAC_DB_Page_Profile@@ (client.dll): constructor; str "PostGameScoreboard".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_db_page_profile.h"

using namespace panorama;

// client.dll:0x0dde60
CDAC_DB_Page_Profile::CDAC_DB_Page_Profile(CPanel2D* pParent, const char* pchPanelID)
    : CDAC_DB_Page(pParent, pchPanelID), m_pMatchList(nullptr), m_pPostGameScoreboard(nullptr), m_nMatchPage(1),
      m_nMatchesShown(0), m_ulOldestMatchID(~0ull)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_profile.xml", false, false);
    RegisterEventHandler(g_Event_DACProfileSelectTab, this, this, &CDAC_DB_Page_Profile::OnSelectTab);
    RegisterEventHandler(g_Event_DACProfileBotMatchFilterChanged, this, this, &CDAC_DB_Page_Profile::OnBotMatchFilterChanged);
    RegisterEventHandler(g_Event_DACProfileLoadMoreMatches, this, this, &CDAC_DB_Page_Profile::OnLoadMoreMatches);
    RegisterEventHandler(g_Event_DACProfileShowMatchStats, this, this, &CDAC_DB_Page_Profile::OnShowMatchStats);
    RegisterEventHandler(g_Event_DACProfileCloseMatchStats, this, this, &CDAC_DB_Page_Profile::OnCloseMatchStats);
    RegisterEventHandler(g_Event_DACPostGameScoreboardChangedPage, this, this, &CDAC_DB_Page_Profile::OnPostGameScoreboardChangedPage);
    panorama::IUIPanel* pMatchList = m_pPanel->FindChildInLayoutFileRequired("MatchList");
    m_pMatchList = pMatchList ? static_cast<CPanel2D*>(pMatchList->ClientPtr()) : nullptr;
    panorama::IUIPanel* pPostGameScoreboard = m_pPanel->FindChildInLayoutFileRequired("PostGameScoreboard");
    m_pPostGameScoreboard = pPostGameScoreboard ? static_cast<CPanel2D*>(pPostGameScoreboard->ClientPtr()) : nullptr;
}

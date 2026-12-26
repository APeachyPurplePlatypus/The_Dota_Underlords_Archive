// src: RTTI .?AVCDAC_DB_Page_Heropedia_Heroes@@ (client.dll): constructor; str "NamePageContainer".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_event_registration.h"
#include "../../include/source2/client_db_page_heropedia_heroes.h"

using namespace panorama;

// client.dll:0x0b6cd0
CDAC_DB_Page_Heropedia_Heroes::CDAC_DB_Page_Heropedia_Heroes(CPanel2D* pParent, const char* pchPanelID)
    : CDAC_DB_Page(pParent, pchPanelID), m_nViewMode(0), m_bPopulated(false)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_heropedia_heroes.xml", false, false);
    panorama::IUIPanel* pTierPageContainer = m_pPanel->FindChildInLayoutFileRequired("TierPageContainer");
    m_pTierPage = pTierPageContainer ? static_cast<CPanel2D*>(pTierPageContainer->ClientPtr()) : nullptr;
    panorama::IUIPanel* pNamePageContainer = m_pPanel->FindChildInLayoutFileRequired("NamePageContainer");
    // The by-name page class is only forward-declared in the shared header, hence the C-style cast.
    m_pNamePage = pNamePageContainer ? (CDAC_DB_Page_Heropedia_Heroes_ByName*)pNamePageContainer->ClientPtr() : nullptr;
    RegisterForUnhandledEvent(g_Event_DACHeropediaShowHeroesByTierPage, this, &CDAC_DB_Page_Heropedia_Heroes::OnHeropediaShowHeroesByTierPage);
    RegisterForUnhandledEvent(g_Event_DACHeropediaShowHeroesByNamePage, this, &CDAC_DB_Page_Heropedia_Heroes::OnHeropediaShowHeroesByNamePage);
    RegisterEventHandler(g_Event_DACShowHeroPopup, this, this, &CDAC_DB_Page_Heropedia_Heroes::OnShowHeroPopup);
}

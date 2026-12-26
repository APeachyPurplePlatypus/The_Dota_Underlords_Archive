// src: client.dll batch 37 (gem-w4 r23) - 0x0b6680 (438 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/panorama/panel2d.h"

// src: RTTI .?AVCUI_Page@@ (client.dll:0xd0fa48)
class CUI_Page : public panorama::CPanel2D {
public:
    uint32_t m_nPageFlags; // +0x20

    CUI_Page(panorama::CPanel2D* pParent, const char* pchID)
        : panorama::CPanel2D(pParent, pchID), m_nPageFlags(0) {
        m_pPanel->SetTabIndex(FLT_MAX);
        m_pPanel->SetAcceptsFocus(true);
    }
};

// src: RTTI .?AVCDAC_DB_Page@@ (client.dll:0xd0f758)
class CDAC_DB_Page : public CUI_Page {
public:
    CDAC_DB_Page(panorama::CPanel2D* pParent, const char* pchID)
        : CUI_Page(pParent, pchID) {
        m_pPanel->SetTabIndex(FLT_MAX);
        m_pPanel->SetAcceptsFocus(true);
    }
};

// src: RTTI .?AVCDAC_DB_Page_Heropedia@@ (client.dll:0xd0cea0, client.dll:0x0b6680, 438 B)
class CDAC_DB_Page_Heropedia : public CDAC_DB_Page {
public:
    panorama::IUIPanelClient* m_pHowToPlayTabContainer;  // +0x28
    panorama::IUIPanelClient* m_pSeasonTabContainer;     // +0x30
    panorama::IUIPanelClient* m_pHeroesTabContainer;     // +0x38
    panorama::IUIPanelClient* m_pUnderlordsTabContainer; // +0x40
    panorama::IUIPanelClient* m_pItemsTabContainer;      // +0x48
    panorama::IUIPanelClient* m_pSynergiesTabContainer;  // +0x50
    panorama::IUIPanelClient* m_pCreepsTabContainer;     // +0x58

    CDAC_DB_Page_Heropedia(panorama::CPanel2D* pParent, const char* pchID);
};
static_assert(sizeof(CDAC_DB_Page_Heropedia) == 0x60, "CDAC_DB_Page_Heropedia size");

CDAC_DB_Page_Heropedia::CDAC_DB_Page_Heropedia(panorama::CPanel2D* pParent, const char* pchID)
    : CDAC_DB_Page(pParent, pchID) {
    m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_heropedia.xml", false, false);
    panorama::IUIPanel* pHowToPlay = m_pPanel->FindChildInLayoutFileRequired("HowToPlayTabContainer");
    m_pHowToPlayTabContainer = pHowToPlay ? pHowToPlay->ClientPtr() : nullptr;
    panorama::IUIPanel* pSeason = m_pPanel->FindChildInLayoutFileRequired("SeasonTabContainer");
    m_pSeasonTabContainer = pSeason ? pSeason->ClientPtr() : nullptr;
    panorama::IUIPanel* pUnderlords = m_pPanel->FindChildInLayoutFileRequired("UnderlordsTabContainer");
    m_pUnderlordsTabContainer = pUnderlords ? pUnderlords->ClientPtr() : nullptr;
    panorama::IUIPanel* pHeroes = m_pPanel->FindChildInLayoutFileRequired("HeroesTabContainer");
    m_pHeroesTabContainer = pHeroes ? pHeroes->ClientPtr() : nullptr;
    panorama::IUIPanel* pItems = m_pPanel->FindChildInLayoutFileRequired("ItemsTabContainer");
    m_pItemsTabContainer = pItems ? pItems->ClientPtr() : nullptr;
    panorama::IUIPanel* pSynergies = m_pPanel->FindChildInLayoutFileRequired("SynergiesTabContainer");
    m_pSynergiesTabContainer = pSynergies ? pSynergies->ClientPtr() : nullptr;
    panorama::IUIPanel* pCreeps = m_pPanel->FindChildInLayoutFileRequired("CreepsTabContainer");
    m_pCreepsTabContainer = pCreeps ? pCreeps->ClientPtr() : nullptr;
}

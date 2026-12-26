// src: str "HeroList"; event type client.dll:0x10a91c4 (str "DACShowHeroPopup"), RTTI .?AV?$CUIEvent1@H@panorama@@
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_db_page_heropedia_heroes.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/panorama_event.h"

// guess: class shape (as in 0x1b8b20_DACShowHeroPopup_CreateEventFromString.cpp); name from the registered event string.
class DACShowHeroPopup {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a91c4

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nUnitID) {
        return new panorama::CUIEvent1<int>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nUnitID);
    }
};

// guess: name. The hero card of the heropedia. src: client.dll:0x9ea70
panorama::CPanel2D* CreateHeroCard(const DACUnitDef* pUnitDef, panorama::CPanel2D* pParent);

// client.dll:0x0b7750
bool CDAC_DB_Page_Heropedia_Heroes_ByName::SetHeroList(HeropediaHeroLists_t* pList) {
    if (m_bPopulated)
        return true;
    m_bPopulated = true;

    panorama::IUIPanel* pHeroListPanel = m_pPanel->FindChildInLayoutFile("HeroList");
    panorama::CPanel2D* pHeroList = pHeroListPanel ? static_cast<panorama::CPanel2D*>(pHeroListPanel->ClientPtr()) : nullptr;
    for (int nUnitID : pList->m_vecHeroes) {
        const DACUnitDef* pUnitDef = g_pDACGameManager->FindUnitDefinition(nUnitID);
        panorama::CPanel2D* pHeroCard = !pUnitDef ? nullptr : CreateHeroCard(pUnitDef, pHeroList);
        pHeroCard->SetOnActivate(DACShowHeroPopup::MakeEvent(pHeroCard, nUnitID));
    }
    return true;
}

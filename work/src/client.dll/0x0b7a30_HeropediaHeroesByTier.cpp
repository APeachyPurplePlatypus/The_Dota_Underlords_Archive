#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_db_page_heropedia_heroes.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/tier1/fmtstr.h"

#include "source2/client_hero_popup_event.h"

using panorama::CPanel2D;

// src: guess - "TierList" and "TierSnippet" in client.dll:0x0b7a30
bool CDAC_DB_Page_Heropedia_Heroes_ByTier::SetHeroList(HeropediaHeroLists_t* pList)
{
    if (m_bPopulated)
        return true;
    m_bPopulated = true;

    constexpr int tierCount = 5;
    CUtlVector<const DACUnitDef*> heroesByTier[tierCount];
    for (int id : pList->m_vecHeroes) {
        const DACUnitDef* hero = g_pDACGameManager->FindUnitDefinition(id);
        if (hero && !hero->m_bNeutralCreep && hero->m_nDraftTier > 0)
            heroesByTier[hero->m_nDraftTier - 1].AddToTail(hero);
    }

    CPanel2D* tierList = FindChildInLayoutFileRequired("TierList");
    for (int i = 0; i < tierCount; ++i) {
        const int tier = i + 1;
        CPanel2D* panel = new CPanel2D(tierList, CFmtStr("TierPanel_%d", tier - 1));
        panel->m_pPanel->LoadLayoutSnippet("TierSnippet");
        panel->SetDialogVariableInt("tier_number", tier);
        panel->SetDialogVariableInt("item_tier", tier);
        panel->AddClass(CFmtStr("Tier%d", tier));

        CPanel2D* heroList = panel->FindChildInLayoutFile("HeroList");
        for (const DACUnitDef* hero : heroesByTier[i]) {
            CPanel2D* entry = CreateHeroCard(hero, heroList);
            entry->SetOnActivate(DACShowHeroPopup::MakeEvent(entry, hero->m_nID));
        }
    }
    return true;
}

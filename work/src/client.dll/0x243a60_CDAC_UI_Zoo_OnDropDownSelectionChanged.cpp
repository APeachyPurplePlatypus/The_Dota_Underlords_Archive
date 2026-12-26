// src: RTTI .?AVCDAC_UI_Zoo@@ (the layout file://{resources}/layout/dac_ui_zoo.xml); str "HeroesPage", "HeroEntry%d", "SceneView",
//      "unit_id", "Cost%d", "HeroVisible"; the handler that the constructor (client.dll:0x242b10) registers for the event
//      DropDownSelectionChanged (client.dll:0x104cde0). Link-time code (/GL): each CFmtStr keeps a slot of its own.
#include <algorithm>
#include <stdlib.h>

#include "include/dac_ui_zoo.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/tier1/fmtstr.h"

// The cheaper unit first; units of one price by id. src: client.dll:0x2492f0 guess: name
struct UnitDefCostLess {
    bool operator()(const DACUnitDef* const& pLeft, const DACUnitDef* const& pRight) const {
        if (pLeft->m_nGoldCost != pRight->m_nGoldCost)
            return pLeft->m_nGoldCost < pRight->m_nGoldCost;
        return pLeft->m_nID < pRight->m_nID;
    }
};

static const int HEROES_PER_PAGE = 5; // guess: name

// client.dll:0x243a60 (1066 B)
bool CDAC_UI_Zoo::OnDropDownSelectionChanged(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel) {
    if (!m_pHeroDropdown)
        return true;
    panorama::IUIPanel* pSource = pPanel.GetUIPanel();
    if (pSource != m_pHeroDropdown->UIPanel())
        return true;

    panorama::IUIPanel* pPageUI = m_pPanel->FindChild("HeroesPage");
    panorama::CPanel2D* pHeroesPage = pPageUI ? static_cast<panorama::CPanel2D*>(pPageUI->ClientPtr()) : nullptr;
    if (!pHeroesPage)
        return true;

    CUtlVector<const DACUnitDef*> vecUnits;
    for (const DACUnitDef* pUnit : *static_cast<const CUtlVector<const DACUnitDef*>*>(g_pDACGameManager->GetUnitDefinitions())) {
        vecUnits.AddToTail(pUnit);
    }
    std::sort(vecUnits.begin(), vecUnits.end(), UnitDefCostLess());

    int nPage = 0;
    const char* pchOption = m_pHeroDropdown->m_pOption.Get()->m_pPanel->GetID();
    if (pchOption)
        nPage = atoi(pchOption + 4); // the options are called "Page%d"

    for (int i = 0; i < HEROES_PER_PAGE; i++) {
        int nUnit = nPage * HEROES_PER_PAGE + i;
        if (nUnit < vecUnits.Count()) {
            panorama::CPanel2D* pEntry = pHeroesPage->FindChildInLayoutFile(CFmtStr("HeroEntry%d", i));
            if (pEntry) {
                panorama::IUIPanel* pSceneUI = pEntry->m_pPanel->FindChild("SceneView");
                panorama::CPanel2D* pScene = pSceneUI ? static_cast<panorama::CPanel2D*>(pSceneUI->ClientPtr()) : nullptr;
                if (pScene) {
                    pScene->m_pPanel->SetAttribute("unit_id", vecUnits[nUnit]->m_nID);
                    pEntry->SwitchClass("Cost", CFmtStr("Cost%d", vecUnits[nUnit]->m_nGoldCost));
                }
                pEntry->AddClass("HeroVisible");
            }
        } else {
            panorama::CPanel2D* pEntry = pHeroesPage->FindChildInLayoutFile(CFmtStr("HeroEntry%d", i));
            if (pEntry)
                pEntry->m_pPanel->RemoveClass("HeroVisible");
        }
    }
    return true;
}

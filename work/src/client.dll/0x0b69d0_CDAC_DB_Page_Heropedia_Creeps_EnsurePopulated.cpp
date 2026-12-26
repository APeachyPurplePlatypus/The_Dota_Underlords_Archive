// src: str "CreepList", "RoundSnippet", "gameStateRound", "DAC_LootRound_Desc%d", "NeutralRound%d" (client.dll:0xb69d0)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tier0_memalloc.h"
#include "source2/client_ui_popup_heropedia.h"
#include "source2/client_ui_notification_items.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/tier1/fmtstr.h"

// client.dll:0xb69d0
void CDAC_DB_Page_Heropedia_Creeps::EnsurePopulated() {
    if (m_bPopulated)
        return;
    m_bPopulated = true;

    panorama::CPanel2D* pCreepList = FindChildInLayoutFileRequired("CreepList");
    pCreepList->m_pPanel->RemoveAndDeleteChildren();
    for (const DAC_WaveData_t* pWave : *static_cast<const CUtlVector<DAC_WaveData_t*>*>(g_pDACGameManager->GetWaveDefinitions())) {
        if (pWave->m_nRound < 1 || pWave->m_nRound > 100)
            continue;
        panorama::CPanel2D* pRound = ::new panorama::CPanel2D(pCreepList, nullptr);
        pRound->m_pPanel->LoadLayoutSnippet("RoundSnippet");
        pRound->SetDialogVariableInt("gameStateRound", pWave->m_nRound);
        pRound->SetDialogVariableLocString("round_name", pWave->m_strDisplayName.Get());
        pRound->SetDialogVariableLocString("round_description", CFmtStr("DAC_LootRound_Desc%d", pWave->m_nRound));
        panorama::IUIPanel* pImage = pRound->m_pPanel->FindChildTraverse("LootRoundImage");
        SetImageSource(pImage ? static_cast<panorama::CImagePanel*>(pImage->ClientPtr()) : nullptr,
                       CFmtStr("file://{images}/hud/neutral_round%d_vs_small.png", pWave->m_nRound));
        pRound->AddClass(CFmtStr("NeutralRound%d", pWave->m_nRound));
    }
}

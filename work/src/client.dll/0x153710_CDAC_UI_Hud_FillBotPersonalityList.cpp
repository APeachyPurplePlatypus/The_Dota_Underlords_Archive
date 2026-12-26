// src: str "Personality_%d", "ItemType_BotPersonality", "personalityID" (client.dll:0x153710); called by InitHud and
//      CDAC_UI_Hud::OnGameManagerChanged (client.dll:0x153690)
#include "source2/tier0_memalloc.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/tier1/fmtstr.h"

// Leading members; the whole record is in work/src/host.dll/0x1de7c0_DAC_BotPersonality_dtor.cpp.
struct DAC_BotPersonality_t : public IDACGameDefinition {
    int32_t m_nID;         // +0x08
    const char* m_pszName; // +0x10
};

// client.dll:0x153710
void CDAC_UI_Hud::FillBotPersonalityList() {
    m_pBotPersonalityList->m_pPanel->RemoveAndDeleteChildren();

    IDACGameManager* pGameManager = g_pDACGameManager;
    m_pSelectedBotPersonality = nullptr;
    for (const DAC_BotPersonality_t* pPersonality :
         *static_cast<const CUtlVector<DAC_BotPersonality_t*>*>(pGameManager->GetBotPersonalityDefinitions())) {
        int nPersonalityID = pPersonality->m_nID;
        panorama::CPanel2D* pOption = ::new panorama::CPanel2D(m_pBotPersonalityList, CFmtStr("Personality_%d", nPersonalityID));
        AddDebugBotOption(pOption);
        pOption->m_pPanel->AddClass("ItemType_BotPersonality");
        pOption->m_pPanel->SetAttribute("personalityID", nPersonalityID);
        pOption->m_pPanel->SetAttribute("personalityName", pPersonality->m_pszName);
        panorama::CLabel* pLabel = ::new panorama::CLabel(pOption, CFmtStr("Bot_%d", nPersonalityID));
        pLabel->SetText(pPersonality->m_pszName, 0);
    }
}

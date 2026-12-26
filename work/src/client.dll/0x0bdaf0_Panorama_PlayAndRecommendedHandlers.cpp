// src: RTTI (.?AVCDAC_DB_Page_Play@@, .?AVCPanel2D@panorama@@ in client.dll)
//      str ("IsRecommended", "SelectedMode", "SelectedModeTurboLocalBotDifficulty",
//           "SelectedModeTurboGCBotDifficulty", "SelectedModeStandardLocalBotDifficulty",
//           "SelectedModeStandardGCBotDifficulty", "SelectedModeDuosLocalBotDifficulty",
//           "SelectedModeDuosGCBotDifficulty")
//      client.dll:0x0bdaf0, 0x0d4fe0 (2 exact-refs Panorama UI handlers)
// Reconstructed Panorama UI recommended-panel sort comparator and Play page bot-difficulty handler.

#include "../../include/source2/client_panorama_play_recommended_handlers.h"

int ComparePanelsByRecommended(void* pUnused, panorama::CPanel2D* const* ppA, panorama::CPanel2D* const* ppB) {
    (void)pUnused;
    panorama::CPanel2D* pA = *ppA;
    panorama::CPanel2D* pB = *ppB;
    panorama::IUIPanel* pChildA = pA->m_pPanel->GetChild(0);
    panorama::CPanel2D* pClientA = pChildA ? static_cast<panorama::CPanel2D*>(pChildA->ClientPtr()) : nullptr;
    bool bRecA = pClientA->m_pPanel->HasClass("IsRecommended");
    panorama::IUIPanel* pChildB = pB->m_pPanel->GetChild(0);
    panorama::CPanel2D* pClientB = pChildB ? static_cast<panorama::CPanel2D*>(pChildB->ClientPtr()) : nullptr;
    bool bRecB = pClientB->m_pPanel->HasClass("IsRecommended");
    return (bRecA > bRecB) ? -1 : 1;
}

bool CDAC_DB_Page_Play::OnSelectPlayBotDifficultyMode(int32_t nMode) {
    switch (nMode) {
    case 0:
        m_pPanel->SwitchClass("SelectedMode", "SelectedModeTurboLocalBotDifficulty");
        break;
    case 1:
        m_pPanel->SwitchClass("SelectedMode", "SelectedModeTurboGCBotDifficulty");
        break;
    case 2:
        m_pPanel->SwitchClass("SelectedMode", "SelectedModeStandardLocalBotDifficulty");
        break;
    case 3:
        m_pPanel->SwitchClass("SelectedMode", "SelectedModeStandardGCBotDifficulty");
        break;
    case 4:
        m_pPanel->SwitchClass("SelectedMode", "SelectedModeDuosLocalBotDifficulty");
        break;
    case 5:
        m_pPanel->SwitchClass("SelectedMode", "SelectedModeDuosGCBotDifficulty");
        break;
    default:
        break;
    }
    return true;
}

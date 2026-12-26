// src: event "DACRankPopupChangeRank" registered at client.dll:0x1cdc90; str "RankIconNew"
#define PANORAMA_GAME_INLINE_NEW
#include "dac_gcmessages_common.pb.h"
#include "include/p3_dac_ui_factory_panels.h"
#include "source2/client_dac_game_account.h"
#include "source2/client_ui_popup_rank_up.h"

const int k_nMinorRanksPerMajorRank = 10; // guess: name

// client.dll:0x1cda30
bool CDAC_UI_Popup_RankUp::OnChangeRank() {
    panorama::IUIPanel* pPanel = m_pPanel->FindChildInLayoutFileRequired("RankIconNew");
    CDAC_UI_Rank_Icon* pRankIcon = pPanel ? static_cast<CDAC_UI_Rank_Icon*>(pPanel->ClientPtr()) : nullptr;
    const CDACGameAccountClient* pAccount = GetLocalGameAccount();
    if (pRankIcon && pAccount) {
        uint16_t nLevel = pAccount->GetMMRLevel();
        pRankIcon->SetRank(nLevel / k_nMinorRanksPerMajorRank, nLevel % k_nMinorRanksPerMajorRank);
    }
    return true;
}

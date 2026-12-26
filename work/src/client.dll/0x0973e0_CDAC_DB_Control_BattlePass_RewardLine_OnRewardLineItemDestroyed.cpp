// src: event "DACRewardLineItemDestroyed" registered by the constructor client.dll:0x96220; str "RewardGroupProgressBar"
#include "source2/client_db_control_battlepass_reward_line.h"

// client.dll:0x973e0
bool CDAC_DB_Control_BattlePass_RewardLine::OnRewardLineItemDestroyed(const panorama::CPanelPtr<panorama::CPanel2D>& hItem) {
    panorama::CPanel2D* pProgressPanel = m_hProgressPanel.Get();
    panorama::CPanel2D* pItemPanel = hItem.Get();
    if (pItemPanel) {
        panorama::IUIPanel* pProgressBar = pItemPanel->m_pPanel->FindChildTraverse("RewardGroupProgressBar");
        pItemPanel = pProgressBar ? static_cast<panorama::CPanel2D*>(pProgressBar->ClientPtr()) : nullptr;
    }
    if (pProgressPanel == pItemPanel)
        SetProgressPanelItem(panorama::CPanelPtr<panorama::CPanel2D>());
    return true;
}

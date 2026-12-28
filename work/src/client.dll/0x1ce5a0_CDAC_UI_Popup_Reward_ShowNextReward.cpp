// src: str "RewardPopupQueueNotEmpty"
#include "source2/client_ui_popup_reward.h"

// client.dll:0x1ce5a0
bool CDAC_UI_Popup_Reward::ShowNextReward() {
    if (g_vecRewardPopupQueue.Count() > 0) {
        g_vecRewardPopupQueue.Remove(0);
        if (g_vecRewardPopupQueue.Count() > 0) {
            ShowReward(g_vecRewardPopupQueue[0].m_nItemDefIndex);
            m_pPanel->SetHasClass("RewardPopupQueueNotEmpty", g_vecRewardPopupQueue.Count() > 1);
        } else {
            ClosePopup(nullptr);
        }
    }
    return true;
}

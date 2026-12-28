// src: RTTI .?AVCDAC_DB_Control_BattlePass_RewardLine@@ (handler registered by the constructor client.dll:0x96220)
#include "source2/client_db_control_battlepass_reward_line.h"
#include "source2/client_magnifing_scroll_list.h"
#include "source2/panorama_event.h"

// guess: class shape as in 0x095b10_DACBattlePassScrollToRewardContainerIndex_MakeEvent.cpp
class DACBattlePassScrollToRewardContainerIndex {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nGroup); // src: client.dll:0x95b10
};

const float k_flScrollRetryDelay = 0.05f;                          // guess: name (the panel has no layout yet)
const panorama::ScrollBehavior_t k_eScrollToGroup = static_cast<panorama::ScrollBehavior_t>(3); // guess: name

// client.dll:0x981a0
bool CDAC_DB_Control_BattlePass_RewardLine::OnScrollToRewardContainerIndex(int nGroup) {
    if (!UIPanel()->HasBeenLayedOut()) {
        panorama::UIEngine()->DispatchEventAsync(k_flScrollRetryDelay, DACBattlePassScrollToRewardContainerIndex::MakeEvent(this, nGroup));
        return true;
    }
    m_pScrollList->ScrollToItem(nGroup, k_eScrollToGroup, false);
    return true;
}

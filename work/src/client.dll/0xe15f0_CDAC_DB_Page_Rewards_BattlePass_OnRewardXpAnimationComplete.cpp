// src: event "DACBattlepassRewardXpAnimationComplete" registered by the constructor client.dll:0xe0de0; str "purchase"
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_db_page_rewards_battlepass.h"
#include "source2/client_reward_popup_queue.h"

// client.dll:0xe15f0
bool CDAC_DB_Page_Rewards_BattlePass::OnRewardXpAnimationComplete() {
    if (m_bXpAnimationPending) {
        m_bXpAnimationPending = false;
        RewardPopupQueue().RemoveLock("purchase");
    }
    return true;
}

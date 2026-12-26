// src: event "DACBattlepassRewardXpAnimationComplete" registered by the constructor client.dll:0xd7da0; str "ingame"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_dac_postgame.h"
#include "source2/client_reward_popup_queue.h"

// client.dll:0xdb790
bool CDAC_DB_Page_PostGame::OnRewardXpAnimationComplete() {
    RewardPopupQueue().RemoveLock("ingame");
    return true;
}

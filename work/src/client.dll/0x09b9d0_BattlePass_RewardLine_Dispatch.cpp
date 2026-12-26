// src: str "file://{resources}/layout/dac_db_control_battlepass_rewardline.xml" @ client.dll:0xd10920
//      registered in BattlePass reward line panel constructor client.dll:0x096220 (@ 0x0964af)
//      client.dll:0x09b9d0 (58 B) - dispatches BattlePass reward line UI event after 0.5s delay

#include "source2/panorama_event.h"

namespace panorama {
class CPanel2D;
}

extern panorama::IUIEvent* MakeBattlePassRewardLineEvent(panorama::CPanel2D* pTarget); // src: client.dll:0x093550

// src: guess - BattlePass reward line panel event handler that asynchronously dispatches event after 0.5s (client.dll:0x09b9d0)
bool BattlePassRewardLine_OnDispatchDelayedEvent(panorama::CPanel2D* pSelf) {
    panorama::UIEngine()->DispatchEventAsync(0.5f, MakeBattlePassRewardLineEvent(pSelf));
    return true;
}

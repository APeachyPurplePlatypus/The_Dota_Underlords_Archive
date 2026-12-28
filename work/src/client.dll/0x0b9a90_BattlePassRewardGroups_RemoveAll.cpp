// client.dll:0xb9a90 (273 B), CUtlVector<BattlePassRewardGroup_t>::RemoveAll: frees the item list of every reward group.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructor calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_db_control_battlepass_reward_line.h"
#include "../../include/source2/particleslib.h"

// client.dll:0x96930 (443 B), the caller. It is recorded from r32_wave1_dtors.cpp; here it does not match yet, because
// CUtlHashMap and CUtlReference have no destructor in the shared headers.
CDAC_DB_Control_BattlePass_RewardLine::~CDAC_DB_Control_BattlePass_RewardLine() {
    SetProgressPanelItem(panorama::CPanelPtr<panorama::CPanel2D>());
}

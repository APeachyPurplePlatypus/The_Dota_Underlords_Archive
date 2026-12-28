// src: RTTI .?AVCDAC_DB_Control_BattlePass_RewardLine@@ (called by its handler client.dll:0x98060)
#include "source2/client_db_control_battlepass_reward_line.h"

// client.dll:0x09a3d0 (305 B). -1 for an item without a group.
int CDAC_DB_Control_BattlePass_RewardLine::FindGroupOfItem(item_definition_index_t nItemDefIndex) {
    const int i = m_mapItemToGroup.Find(nItemDefIndex);
    return i >= 0 ? m_mapItemToGroup[i] : -1;
}

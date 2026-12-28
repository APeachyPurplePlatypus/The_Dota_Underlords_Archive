// src: event "DACEventDataUpdated", registered by the constructor client.dll:0x96220
// Linked with /GL: the shipped link knows that nobody takes the address of the schema pointer and reads it after the member store.
#include "dac_gcmessages_client.pb.h"
#include "include/w181_dac_event_schema.h"
#include "source2/client_db_control_battlepass_reward_line.h"

// client.dll:0x98230 (104 B)
bool CDAC_DB_Control_BattlePass_RewardLine::OnEventDataUpdated(EventID_t nEventID) {
    m_nEventID = nEventID;
    const CDACEventSchema* pSchema = CDACEventSchema::GetActiveSchema();
    if (m_nStartXp > pSchema->GetCurrency(pSchema->m_nLevelCurrencyID).balance())
        m_nTargetXp = -1;
    if (m_nTargetXp < 0 && !m_bUnk1AC)
        UpdateRewards();
    return true;
}

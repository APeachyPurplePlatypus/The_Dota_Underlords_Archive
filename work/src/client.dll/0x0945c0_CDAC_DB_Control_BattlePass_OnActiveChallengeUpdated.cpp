// src: event "DACActiveChallengeUpdated" registered by the constructor client.dll:0x93ea0
#include "source2/client_battlepass_cache.h"
#include "source2/client_dac_db_control_battlepass.h"

// client.dll:0x945c0
bool CDAC_DB_Control_BattlePass::OnActiveChallengeUpdated(EventID_t) {
    UpdateEvent(GetBattlepassCache().m_nEventID);
    return true;
}

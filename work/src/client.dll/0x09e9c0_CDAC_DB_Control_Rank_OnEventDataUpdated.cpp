// src: event "DACEventDataUpdated" registered by the constructor client.dll:0x9e4e0
#include "source2/client_battlepass_cache.h"
#include "source2/client_dac_db_control_rank.h"

// client.dll:0x9e9c0
bool CDAC_DB_Control_Rank::OnEventDataUpdated(EventID_t nEventID) {
    // The shipped code keeps the store of the argument but no effect of it: nothing is left to do for the active event.
    if (GetBattlepassCache().m_nEventID.m_nValue != nEventID.m_nValue)
        return true;
    return true;
}

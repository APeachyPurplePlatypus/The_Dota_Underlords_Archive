// src: event "DACEventDataUpdated" registered by the constructor client.dll:0xa5870
#include "source2/client_battlepass_cache.h"
#include "source2/client_dac_db_page_world_map.h"

// client.dll:0xa8a10
bool CDAC_DB_Page_Challenge_World_Map::OnEventDataUpdated(EventID_t nEventID) {
    if (GetBattlepassCache().m_nEventID.m_nValue == nEventID.m_nValue) {
        UpdateZones();
        UpdateMapState();
    }
    return true;
}

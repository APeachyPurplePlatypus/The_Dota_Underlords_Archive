// src: event "DACEventCurrencyUpdated" (0x10a8b14), registered by the CDAC_DB_Page_Challenge_World_Map constructor
//      client.dll:0xa5870; argument types from RTTI .?AV?$CUIEvent2@VEventID_t@@VEventCurrencyID_t@@@panorama@@
#include "include/w181_dac_event_schema.h"
#include "source2/client_dac_db_page_world_map.h"

// client.dll:0x0a8db0
bool CDAC_DB_Page_Challenge_World_Map::OnEventCurrencyUpdated(EventID_t, EventCurrencyID_t nCurrencyID) {
    if (CDACEventSchema::GetActiveSchema()->m_nCurrencyID.m_nValue == nCurrencyID.m_nValue) {
        m_bUnk94 = false;
        m_bCurrencyChanged = true;
    }
    return true;
}

// src: event "DACCityCrawlCompleteEverything", registered by the constructor client.dll:0xa5870
#include "source2/client_dac_db_page_world_map.h"

// client.dll:0xb2a50 (66 B)
bool CDAC_DB_Page_Challenge_World_Map::OnCityCrawlCompleteEverything() {
    CompleteZone(1);
    CompleteZone(2);
    CompleteZone(3);
    CompleteZone(4);
    return true;
}

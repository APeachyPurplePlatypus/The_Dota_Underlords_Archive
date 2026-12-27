// src: RTTI (.?AVCDAC_DB_Page_Credits@@ in client.dll:0x0b39a0)
// Reconstructed CDAC_DB_Page_Credits::~CDAC_DB_Page_Credits.

#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_db_page_credits.h"
#include "../../include/source2/tier1/kv3.h"

// client.dll:0x0b39a0 (158 B). The four lists are destroyed out of line, by the destructor of CUtlVector<DACCreditsEntry_t>
// (client.dll:0x0baa10, 338 B).
CDAC_DB_Page_Credits::~CDAC_DB_Page_Credits() {
    delete m_pCreditsData;
}

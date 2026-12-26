// src: RTTI (.?AVCDAC_DB_Page_Loadout@@ in client.dll:0x0cbe60)
// Reconstructed CDAC_DB_Page_Loadout::~CDAC_DB_Page_Loadout.

#include "../../include/source2/client_db_page_loadout.h"

// client.dll:0x0cbe60 (193 B)
CDAC_DB_Page_Loadout::~CDAC_DB_Page_Loadout() {
    m_LoadoutState.Shutdown();
}

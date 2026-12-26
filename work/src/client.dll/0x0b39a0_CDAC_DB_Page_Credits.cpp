// src: RTTI (.?AVCDAC_DB_Page_Credits@@ in client.dll:0x0b39a0)
// Reconstructed CDAC_DB_Page_Credits::~CDAC_DB_Page_Credits.

#include "../../include/source2/client_db_page_credits.h"

// client.dll:0x0b39a0 (158 B)
CDAC_DB_Page_Credits::~CDAC_DB_Page_Credits() {
    if (m_pCreditsData) {
        delete m_pCreditsData;
    }
}

// src: RTTI .?AVCDAC_DB_Page_Credits@@ (client.dll:0x0b3760, 139 B x4 twins = 556 B:
//      0x0b3760, 0x0cb6a0, 0x199250, 0x93d330).
//      Panel factory calling out-of-line constructor client.dll:0x0b37f0.
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_db_page_credits.h"

using namespace panorama;

// client.dll:0x0b3760
CPanel2D* CreatePanel_CDAC_DB_Page_Credits(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_DB_Page_Credits(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

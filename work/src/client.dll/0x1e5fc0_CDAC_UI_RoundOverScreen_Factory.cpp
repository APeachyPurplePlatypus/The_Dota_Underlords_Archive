// src: RTTI .?AVCDAC_UI_RoundOverScreen@@ (client.dll:0x1e5fc0, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x1e6b60 (sizeof == 0x158).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_ui_round_over_screen.h"

using namespace panorama;

// client.dll:0x1e5fc0
CPanel2D* CreatePanel_CDAC_UI_RoundOverScreen(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_RoundOverScreen(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

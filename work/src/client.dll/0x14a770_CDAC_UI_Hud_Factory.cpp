// src: RTTI .?AVCDAC_UI_Hud@@ (client.dll:0x14a770, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x14e700 (sizeof == 0x260).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_panorama_social_hud_handlers.h"

using namespace panorama;

// client.dll:0x14a770
CPanel2D* CreatePanel_CDAC_UI_Hud(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_Hud(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

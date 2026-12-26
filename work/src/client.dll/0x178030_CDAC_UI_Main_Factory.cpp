// src: RTTI .?AVCDAC_UI_Main@@ (client.dll:0x178030, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x178ed0 (sizeof == 0x158).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_ui_main.h"

using namespace panorama;

// client.dll:0x178030
CPanel2D* CreatePanel_CDAC_UI_Main(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_Main(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

// src: RTTI .?AVCDAC_UI_Match_Intro@@ (client.dll:0x184460, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x184e80 (sizeof == 0x48).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_ui_match_intro.h"

using namespace panorama;

// client.dll:0x184460
CPanel2D* CreatePanel_CDAC_UI_Match_Intro(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_Match_Intro(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

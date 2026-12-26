// src: RTTI .?AVCDAC_UI_WorldDebug@@ (client.dll:0x244ef0, 110 B).
//      Panel factory calling out-of-line constructor client.dll:0x244f60 (sizeof == 0x288).
// guess: free-function name CreatePanel_CDAC_UI_WorldDebug (same convention as other client panel factories).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_ui_world_debug.h"

using namespace panorama;

// client.dll:0x244ef0
CPanel2D* CreatePanel_CDAC_UI_WorldDebug(const char* pchPanelID, IUIPanel* pParent) {
    (void)pchPanelID;
    return new CDAC_UI_WorldDebug(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr);
}

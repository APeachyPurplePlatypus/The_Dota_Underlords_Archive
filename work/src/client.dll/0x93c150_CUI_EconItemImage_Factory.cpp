// src: RTTI .?AVCUI_EconItemImage@@ (client.dll:0x93c150, 172 B).
//      Panel factory reusing existing client_ui_econ_item_image.h (inline CUI_EconItemImage ctor).
// guess: free-function name CreatePanel_CUI_EconItemImage (same convention as other client panel factories).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_ui_econ_item_image.h"

using namespace panorama;

// client.dll:0x93c150
CPanel2D* CreatePanel_CUI_EconItemImage(const char* pchPanelID, IUIPanel* pParent) {
    return new CUI_EconItemImage(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

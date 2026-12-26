// src: RTTI .?AVCDAC_UI_Puzzle_Shop@@ (client.dll:0x1db5c0, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x1dc2b0 (sizeof == 0xe0).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_UI_Puzzle_Shop : public CPanel2D {
public:
    CDAC_UI_Puzzle_Shop(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1dc2b0

    uint64_t m_aFields[24]; // +0x20..+0xe0
};
static_assert(sizeof(CDAC_UI_Puzzle_Shop) == 0xe0, "CDAC_UI_Puzzle_Shop size");

// client.dll:0x1db5c0
CPanel2D* CreatePanel_CDAC_UI_Puzzle_Shop(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_Puzzle_Shop(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

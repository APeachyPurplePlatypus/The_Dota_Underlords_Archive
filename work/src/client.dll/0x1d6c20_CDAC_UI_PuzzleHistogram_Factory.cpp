// src: RTTI .?AVCDAC_UI_PuzzleHistogram@@ (client.dll:0x1d6c20, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x1d72a0 (sizeof == 0xd8).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_UI_PuzzleHistogram : public CPanel2D {
public:
    CDAC_UI_PuzzleHistogram(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1d72a0

    uint64_t m_aFields[23]; // +0x20..+0xd8
};
static_assert(sizeof(CDAC_UI_PuzzleHistogram) == 0xd8, "CDAC_UI_PuzzleHistogram size");

// client.dll:0x1d6c20
CPanel2D* CreatePanel_CDAC_UI_PuzzleHistogram(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_PuzzleHistogram(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

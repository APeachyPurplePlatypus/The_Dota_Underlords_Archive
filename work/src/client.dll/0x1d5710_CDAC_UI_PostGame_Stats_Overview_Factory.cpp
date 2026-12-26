// src: RTTI .?AVCDAC_UI_PostGame_Stats_Overview@@ (client.dll:0x1d5710, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x1d57a0 (sizeof == 0xc0).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_UI_PostGame_Stats_Overview : public CPanel2D {
public:
    CDAC_UI_PostGame_Stats_Overview(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1d57a0

    uint64_t m_aFields[20]; // +0x20..+0xc0
};
static_assert(sizeof(CDAC_UI_PostGame_Stats_Overview) == 0xc0, "CDAC_UI_PostGame_Stats_Overview size");

// client.dll:0x1d5710
CPanel2D* CreatePanel_CDAC_UI_PostGame_Stats_Overview(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_PostGame_Stats_Overview(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

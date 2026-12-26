// src: RTTI .?AVCDAC_UI_Scoreboard@@ (client.dll:0x1f45e0, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x1f4b30 (sizeof == 0x100).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_UI_Scoreboard : public CPanel2D {
public:
    CDAC_UI_Scoreboard(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1f4b30

    uint64_t m_aFields[28]; // +0x20..+0x100
};
static_assert(sizeof(CDAC_UI_Scoreboard) == 0x100, "CDAC_UI_Scoreboard size");

// client.dll:0x1f45e0
CPanel2D* CreatePanel_CDAC_UI_Scoreboard(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_Scoreboard(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

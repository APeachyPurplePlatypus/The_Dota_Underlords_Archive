// src: RTTI .?AVCDAC_UI_Leaderboard_Duos@@ (client.dll:0x171a50, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x171d40 (sizeof == 0xd0).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_UI_Leaderboard_Duos : public CPanel2D {
public:
    CDAC_UI_Leaderboard_Duos(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x171d40

    uint64_t m_aFields[22]; // +0x20..+0xd0
};
static_assert(sizeof(CDAC_UI_Leaderboard_Duos) == 0xd0, "CDAC_UI_Leaderboard_Duos size");

// client.dll:0x171a50
CPanel2D* CreatePanel_CDAC_UI_Leaderboard_Duos(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_Leaderboard_Duos(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

// src: RTTI .?AVCDAC_UI_RewardItemScenePanel@@ (client.dll:0x1e21e0, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x1e2270 (sizeof == 0x168).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_UI_RewardItemScenePanel : public CPanel2D {
public:
    CDAC_UI_RewardItemScenePanel(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1e2270

    uint64_t m_aFields[41]; // +0x20..+0x168
};
static_assert(sizeof(CDAC_UI_RewardItemScenePanel) == 0x168, "CDAC_UI_RewardItemScenePanel size");

// client.dll:0x1e21e0
CPanel2D* CreatePanel_CDAC_UI_RewardItemScenePanel(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_RewardItemScenePanel(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

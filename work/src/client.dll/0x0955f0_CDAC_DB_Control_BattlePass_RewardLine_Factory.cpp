// src: RTTI .?AVCDAC_DB_Control_BattlePass_RewardLine@@ (client.dll:0x0955f0, 139 B).
//      Panel factory calling out-of-line constructor client.dll:0x096220 (sizeof == 0x1e8).
// guess: free-function name CreatePanel_<Class> (same convention as 0x0b6c40_CDAC_DB_Page_Heropedia_Heroes_Factory.cpp).

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"

using namespace panorama;

class CDAC_DB_Control_BattlePass_RewardLine : public CPanel2D {
public:
    CDAC_DB_Control_BattlePass_RewardLine(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x096220

    uint64_t m_aFields[57]; // +0x20..+0x1e8
};
static_assert(sizeof(CDAC_DB_Control_BattlePass_RewardLine) == 0x1e8, "CDAC_DB_Control_BattlePass_RewardLine size");

// client.dll:0x0955f0
CPanel2D* CreatePanel_CDAC_DB_Control_BattlePass_RewardLine(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_DB_Control_BattlePass_RewardLine(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

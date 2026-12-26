// src: RTTI .?AVCDAC_HUD_RankDisplay@@ (vtable client.dll:0xd1efb0; base panorama::CPanel2D);
//      str "DACHudUpdate" (event global client.dll:0x10a8f28).
//      Panel factory (client.dll:0x0f1cb0, 214 B) with inlined constructor.
// src: guess - free-function name CreatePanel_CDAC_HUD_RankDisplay, handler name OnHudUpdate, member name m_vecRankEntries.
// Link-time form: built with /GL and linked (work/toolchain/link_ltcg.py). Plain compile reads g_pUIEngine after
// the vtable and CUtlVector stores; shipped code and /GL build hoist the g_pUIEngine load before them.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/panorama/iuiengine.h"
#include "../../include/source2/tier1/utlvector.h"

using namespace panorama;

extern CPanoramaSymbol g_Event_DACHudUpdate; // src: client.dll:0x10a8f28 (CUIEvent0 "DACHudUpdate")

// src: RTTI .?AVCDAC_HUD_RankDisplay@@ (vtable client.dll:0xd1efb0, sizeof 0x38)
class CDAC_HUD_RankDisplay : public CPanel2D {
public:
    CDAC_HUD_RankDisplay(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID)
    {
        if (g_pUIEngine) {
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACHudUpdate,
                UtlMakeDelegate(this, &CDAC_HUD_RankDisplay::OnHudUpdate));
        }
    }
    virtual ~CDAC_HUD_RankDisplay() override; // src: client.dll:0x0f1d90

    bool OnHudUpdate(); // src: client.dll:0x0f1e40

    CUtlVector<void*> m_vecRankEntries; // +0x20..+0x38
};
static_assert(offsetof(CDAC_HUD_RankDisplay, m_vecRankEntries) == 0x20, "CDAC_HUD_RankDisplay::m_vecRankEntries");
static_assert(sizeof(CDAC_HUD_RankDisplay) == 0x38, "CDAC_HUD_RankDisplay size");

// client.dll:0x0f1cb0
CPanel2D* CreatePanel_CDAC_HUD_RankDisplay(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_HUD_RankDisplay(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

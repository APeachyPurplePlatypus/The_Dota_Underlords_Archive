// src: RTTI .?AVCDAC_DB_Page_Play@@ (client.dll vtable 0xd141e8);
//      str "TurboMatchmakingTypeButtonRanked" (0xd186f8), "StandardMatchmakingTypeButtonRanked" (0xd18758),
//      "DuosMatchmakingTypeButtonRanked" (0xd18738); disasm client.dll:0x0d4360 (206 B).
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

class CDAC_DB_Page_Play : public panorama::CPanel2D {
public:
    // src: guess - enables or disables the three ranked matchmaking mode buttons on the Play page
    void SetRankedButtonsEnabled(bool bEnabled);
};

void CDAC_DB_Page_Play::SetRankedButtonsEnabled(bool bEnabled) {
    FindChildInLayoutFileRequired("TurboMatchmakingTypeButtonRanked")->m_pPanel->SetEnabled(bEnabled);
    FindChildInLayoutFileRequired("StandardMatchmakingTypeButtonRanked")->m_pPanel->SetEnabled(bEnabled);
    FindChildInLayoutFileRequired("DuosMatchmakingTypeButtonRanked")->m_pPanel->SetEnabled(bEnabled);
}

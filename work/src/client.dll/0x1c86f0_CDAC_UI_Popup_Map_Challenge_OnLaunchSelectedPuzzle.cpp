// src: RTTI .?AVCDAC_UI_Popup_Map_Challenge@@, constructor registers this handler at client.dll:0x1c5f0d.
#include "source2/client_ui_popup_map_challenge.h"

enum EDACLastGameLaunchOrigin : int32_t {
    k_EDACLastGameLaunchOrigin_Challenge = 2, // guess: same origin as OnLaunchSelectedStreetfight
};

namespace panorama {
IUIEvent* CreateUIEvent3_147d90(CPanel2D*, DACPuzzleID_t, bool, EDACLastGameLaunchOrigin);
}

// src: guess - dispatch DACLaunchPuzzle for the selected puzzle, client.dll:0x1c86f0
bool CDAC_UI_Popup_Map_Challenge::OnLaunchSelectedPuzzle() {
    if (m_nPuzzleID.m_nValue != 0)
        panorama::UIEngine()->DispatchEvent(
            panorama::CreateUIEvent3_147d90(this, m_nPuzzleID, false, k_EDACLastGameLaunchOrigin_Challenge));
    return true;
}

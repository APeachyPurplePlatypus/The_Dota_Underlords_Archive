// src: RTTI (.?AVCDAC_DB_Control_Intro_Logo@@, .?AVCDAC_UI_Panorama_Tutorial@@ in client.dll)
//      str ("Hidden", "PlaybackClass", "Pineapple", "FoodType", "WolfPeach", "Fig")
//      client.dll:0x09e4a0, 0x1a1c50 (2 exact-refs SwitchClass handlers)
// Reconstructed Panorama UI SwitchClass event handlers.

#include "../../include/source2/client_panorama_switchclass_handlers.h"

bool CDAC_DB_Control_Intro_Logo::OnHidePlayback() {
    m_nPlaybackState = 3;
    m_pPanel->SwitchClass("PlaybackClass", "Hidden");
    return true;
}

bool CDAC_UI_Panorama_Tutorial::OnSelectFoodType(int32_t nFoodType) {
    if (nFoodType == 0) {
        m_pPanel->SwitchClass("FoodType", "Pineapple");
    } else if (nFoodType == 1) {
        m_pPanel->SwitchClass("FoodType", "WolfPeach");
    } else {
        m_pPanel->SwitchClass("FoodType", "Fig");
    }
    return true;
}

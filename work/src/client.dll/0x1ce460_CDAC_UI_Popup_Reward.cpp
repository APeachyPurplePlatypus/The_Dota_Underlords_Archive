// src: RTTI (.?AVCDAC_UI_Popup_Reward@@ in client.dll:0x1ce460)
// Reconstructed CDAC_UI_Popup_Reward::~CDAC_UI_Popup_Reward.

#include "../../include/source2/client_ui_popup_reward.h"

CDAC_UI_Popup_Reward::~CDAC_UI_Popup_Reward() {
    if (g_pActivePopupReward == this) {
        g_pActivePopupReward = nullptr;
    }
}

// src: RTTI (.?AVCDAC_UI_Popup_Reward@@ in client.dll:0x1ce460)
// Reconstructed CDAC_UI_Popup_Reward::~CDAC_UI_Popup_Reward.

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructor calls the sized operator delete (client.dll:0xacbeb0)
#include "../../include/source2/client_ui_popup_reward.h"

CDAC_UI_Popup_Reward::~CDAC_UI_Popup_Reward() {
    if (g_pActivePopupReward == this) {
        g_pActivePopupReward = nullptr;
    }
}

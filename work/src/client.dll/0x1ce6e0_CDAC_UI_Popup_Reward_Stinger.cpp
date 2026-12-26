// client.dll:0x1ce6e0: CDAC_UI_Popup_Reward, vtable slot 79 (RTTI .?AVCDAC_UI_Popup_Reward@@), str "UL_MusicStinger.RewardEarned"
#include "source2/client_ui_popup_reward.h"
#include "source2/interfaces/isoundopsystem.h"

void CDAC_UI_Popup_Reward::PlayMusicStinger() {
    if (g_pSoundOpSystem) {
        uint32_t nGuid;
        g_pSoundOpSystem->StartSoundEvent(&nGuid, "UL_MusicStinger.RewardEarned");
    }
}

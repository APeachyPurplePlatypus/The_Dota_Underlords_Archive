// src: RTTI .?AVCDAC_DB_Control_Intro_Logo@@ (handlers registered by the factory client.dll:0x09dce0);
//      str "ValveLogo", "PlaybackClass", "InitialBoot", "FadeOut"
#include "source2/client_panorama_battlepass_event_parsers.h"
#include "source2/client_panorama_switchclass_handlers.h"
#include "source2/interfaces/isoundopsystem.h"

// client.dll:0x09e3a0
bool CDAC_DB_Control_Intro_Logo::OnIntroAnimationStart() {
    if (g_pSoundOpSystem) {
        uint32_t nGuid;
        g_pSoundOpSystem->StartSoundEvent(&nGuid, "ValveLogo");
    }
    m_nPlaybackState = 0;
    m_pPanel->SwitchClass("PlaybackClass", "InitialBoot");
    return true;
}

// client.dll:0x09e420
bool CDAC_DB_Control_Intro_Logo::OnIntroAnimationFadeOut() {
    if (m_nPlaybackState == 1) {
        m_nPlaybackState = 2;
        m_pPanel->SwitchClass("PlaybackClass", "FadeOut");
        panorama::UIEngine()->DispatchEventAsync(3.0f, CreateUIEvent_DACIntroAnimationComplete(this));
    }
    return true;
}

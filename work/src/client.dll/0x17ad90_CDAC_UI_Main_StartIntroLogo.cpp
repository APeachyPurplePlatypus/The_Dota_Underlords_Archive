// src: str "-novid", "PlaybackClass", "InitialBoot", "ValveLogo"
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_panorama_switchclass_handlers.h"
#include "source2/tier1/utlvector.h"
#include "source2/client_ui_main.h"
#include "source2/interfaces/isoundopsystem.h"
#include "source2/tier0_commandline.h"

extern "C" __declspec(dllimport) double Plat_FloatTime();

const float k_flIntroSoundFadeTime = 2.0f; // guess: name

// guess: names of the states, see CDAC_DB_Control_Intro_Logo::m_nPlaybackState
enum IntroPlaybackState_t { INTRO_STARTED = 0, INTRO_HIDDEN = 3 };

// client.dll:0x17ad90 (283 B)
void CDAC_UI_Main::StartIntroLogo() {
    m_flIntroStartTime = Plat_FloatTime();
    const bool bSkipIntro = CommandLine()->HasParm("-novid");
    CDAC_DB_Control_Intro_Logo* pIntroLogo = m_pIntroLogo;
    if (bSkipIntro) {
        pIntroLogo->m_nPlaybackState = INTRO_HIDDEN;
        pIntroLogo->m_pPanel->SwitchClass("PlaybackClass", "Hidden");
        return;
    }
    if (pIntroLogo->m_nPlaybackState != INTRO_HIDDEN)
        return;

    if (m_hIntroSound.m_nGuid != 0) {
        g_pWorldMapSoundSystem->StopSoundEvent(m_hIntroSound, k_flIntroSoundFadeTime);
        m_hIntroSound.m_nGuid = 0;
        pIntroLogo = m_pIntroLogo;
    }
    if (g_pSoundOpSystem) {
        uint32_t nGuid;
        g_pSoundOpSystem->StartSoundEvent(&nGuid, "ValveLogo");
    }
    pIntroLogo->m_nPlaybackState = INTRO_STARTED;
    pIntroLogo->m_pPanel->SwitchClass("PlaybackClass", "InitialBoot");
}

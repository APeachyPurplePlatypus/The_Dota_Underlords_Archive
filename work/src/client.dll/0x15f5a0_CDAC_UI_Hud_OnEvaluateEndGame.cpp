// src: events "DACEvaluateEndGame" and "DACFinishEndGame"; str "DAC_Music.WinMatch", "DAC_Music.LoseMatch"
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/dac_client_simulation.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuisoundsystem.h"
#include "source2/tier1/convar.h"

extern ConVar dac_hud_outro_duration; // src: client.dll:0x11488e0 (registrar client.dll:0x10c10)

struct DACFinishEndGame {
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget); // src: client.dll:0x14dd40
};

const float k_flIntroSoundFadeTime = 4.0f; // guess: name
const int k_nPuzzleGameMode = 6;           // guess: name

// client.dll:0x15f5a0
bool CDAC_UI_Hud::OnEvaluateEndGame() {
    if (m_bUnk229 || m_bUnk22a)
        return true;
    if (g_DACClientSimulation.m_nGameMode == k_nPuzzleGameMode || g_DACClientSimulation.m_IndividualPostMatchStats.rounds_size() == 0)
        return true;

    uint32_t nPosition = g_DACClientSimulation.m_IndividualPostMatchStats.position();
    if (m_hIntroSound.m_nGuid != 0) {
        g_pWorldMapSoundSystem->StopSoundEvent(m_hIntroSound, k_flIntroSoundFadeTime);
        m_hIntroSound.m_nGuid = 0;
    }
    if (!m_bPlayedEndGameMusic) {
        if (nPosition == 1)
            panorama::UIEngine()->UISoundSystem()->PlaySound("DAC_Music.WinMatch", 2, 1.0f, 0.5f, 1.0f);
        else
            panorama::UIEngine()->UISoundSystem()->PlaySound("DAC_Music.LoseMatch", 2, 1.0f, 0.5f, 1.0f);
        m_bPlayedEndGameMusic = true;
    }
    panorama::UIEngine()->DispatchEventAsync(dac_hud_outro_duration.GetFloat(), DACFinishEndGame::MakeEvent(this));
    return true;
}

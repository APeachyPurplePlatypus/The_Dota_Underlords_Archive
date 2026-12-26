// src: event "DACShowEndingScreen"; str "PlayOutroAnim", "AnimatePlayers"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_panorama_party_match_event_parsers.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_ui_match_intro.h"
#include "source2/panorama_event.h"
#include "source2/tier1/convar.h"

extern ConVar dac_match_outro_duration; // src: client.dll:0x1149f70

const float k_flIntroSoundFadeTime = 4.0f;       // guess: name
const float k_flPlayersDoneAnimatingDelay = 7.0f; // guess: name

// client.dll:0x185d10
bool CDAC_UI_Match_Intro::OnShowEndingScreen() {
    CDAC_UI_Hud* pHud = g_pDACUIHud;
    if (pHud->m_hIntroSound.m_nGuid != 0) {
        g_pWorldMapSoundSystem->StopSoundEvent(pHud->m_hIntroSound, k_flIntroSoundFadeTime);
        pHud->m_hIntroSound.m_nGuid = 0;
    }
    HideIntro();
    ShowOutroPlayers();
    m_pPanel->AddClass("PlayOutroAnim");
    m_pPanel->AddClass("AnimatePlayers");
    panorama::UIEngine()->DispatchEventAsync(k_flPlayersDoneAnimatingDelay, CreateUIEvent_DACPlayersDoneAnimating(this));
    panorama::UIEngine()->DispatchEventAsync(dac_match_outro_duration.GetFloat(), CreateUIEvent_DACMatchOutroFinish(this));
    m_pPanel->ApplyStyles(true);
    m_bEnding = true;
    return true;
}

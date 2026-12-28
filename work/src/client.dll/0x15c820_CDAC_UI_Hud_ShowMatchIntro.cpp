// src: called by the member client.dll:0x15b670 of CDAC_UI_Hud; str "PlayIntroAnim", "AnimatePlayers", "Stinger.MatchReady"
#define CLIENT_DLL
#include "source2/client_dac_gamerules.h"
#include "source2/dac_client_player_states.h"
#include "source2/client_panorama_party_match_event_parsers.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_ui_match_intro.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuisoundsystem.h"
#include "source2/tier1/convar.h"

extern ConVar dev_hold_match_intro;         // src: client.dll:0x1149be0
extern ConVar dac_match_intro_min_duration; // src: client.dll:0x1149ee0

const float k_flPlayersDoneAnimatingDelay = 7.0f; // guess: name

// client.dll:0x15c820 (397 B)
void CDAC_UI_Hud::ShowMatchIntro(bool bEnding) {
    CDAC_UI_Match_Intro* pMatchIntro = static_cast<CDAC_UI_Match_Intro*>(m_pMatchIntro);
    // The intro is left out in the modes with one opponent, after the first round and in developer mode.
    if (!bEnding) {
        const C_DACGameRules* pGameRules = static_cast<const C_DACGameRules*>(g_pGameRules);
        if (pGameRules && pGameRules->m_bUnk100)
            return;
        if (g_DACClientSimulation.m_pMatchState && g_DACClientSimulation.m_pMatchState->round_number() > 1)
            return;
        switch (g_DACClientSimulation.m_nGameMode) {
        case k_EDACGameMode_Sandbox:
        case k_EDACGameMode_Puzzle:
        case k_EDACGameMode_Tutorial:
            return;
        }
        if (g_DACClientSimulation.m_bInDeveloperMode)
            return;
    }

    pMatchIntro->HideIntro();
    pMatchIntro->ShowOutroPlayers();
    pMatchIntro->m_pPanel->AddClass("PlayIntroAnim");
    pMatchIntro->m_pPanel->AddClass("AnimatePlayers");
    panorama::UIEngine()->DispatchEventAsync(k_flPlayersDoneAnimatingDelay, CreateUIEvent_DACPlayersDoneAnimating(pMatchIntro));
    if (dev_hold_match_intro.GetInt() == 0)
        panorama::UIEngine()->DispatchEventAsync(dac_match_intro_min_duration.GetFloat(), CreateUIEvent_DACMatchIntroFinish(pMatchIntro));
    pMatchIntro->m_pPanel->ApplyStyles(true);
    panorama::UIEngine()->UISoundSystem()->PlaySound("Stinger.MatchReady", 2, 1.0f, 0.5f, 1.0f);
    if (bEnding)
        pMatchIntro->m_bEnding = true;
}

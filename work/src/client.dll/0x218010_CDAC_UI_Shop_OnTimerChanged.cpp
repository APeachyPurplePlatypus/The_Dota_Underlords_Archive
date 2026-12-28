// src: RTTI .?AVCDAC_UI_Shop@@ (handler of the event "DACTimerChanged", registered by its constructor client.dll:0x211b00); str
//      "gameStateTimeLeft", "shopGold", "TimerVisible"
#define CLIENT_DLL
#include "source2/client_ui_shop.h"
#include "source2/dac_client_player_states.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama_dialogvars_p22.h"

extern float GetRoundStateTimeRemaining(const CDACClientSimulation* pSim); // src: client.dll:0x6772c0

const float k_flTimerBarLead = 1.9f;      // guess: name; the bar is empty this long before the round starts
const double k_flTimerBarSeconds = 30.0;  // guess: name; the time that fills the bar
const int32_t k_nLengthPercent = 2;        // guess: name (unit of a CUILength)

// client.dll:0x218010 (287 B)
bool CDAC_UI_Shop::OnTimerChanged() {
    if (!m_pGameStatePanel)
        return true;
    const CMsgPublicPlayerState* pPlayerState = GetLocalPlayerState();
    if (!pPlayerState)
        return true;

    float flTimeRemaining = GetRoundStateTimeRemaining(&g_DACClientSimulation);
    if (g_DACClientSimulation.m_pMatchState && g_DACClientSimulation.m_pMatchState->round_state() != ERoundState_Preparing)
        flTimeRemaining = 0.0f;

    int nSecondsLeft = g_DACClientSimulation.GetRoundTimeRemaining();
    static_cast<panorama::CPanel2DDialogVarOps*>(m_pGameStatePanel)->SetDialogVariable("gameStateTimeLeft", nSecondsLeft);
    static_cast<panorama::CPanel2DDialogVarOps*>(m_pGameStatePanel)->SetDialogVariable("shopGold", pPlayerState->gold());
    m_pPanel->SetHasClass("TimerVisible", nSecondsLeft > 0);

    flTimeRemaining -= k_flTimerBarLead;
    float flPercent = flTimeRemaining > 0.0f ? flTimeRemaining / k_flTimerBarSeconds * 100.0 : 0.0;
    m_pTimerBar->m_pPanel->AccessIUIStyle()->SetWidth(panorama::CUILength{flPercent, k_nLengthPercent});
    return true;
}

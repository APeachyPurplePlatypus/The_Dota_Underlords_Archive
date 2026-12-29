#include "dac_gamemessages.pb.h"
#include "source2/client_dac_match_state.h"
#include "source2/client_ui_underlord_status.h"
#include "source2/dac_client_simulation.h"

// src: guess - DACRefreshUnderlordDisplay and DACMatchStateChanged registered at client.dll:0x22f1d0.
bool CDAC_UI_UnderlordStatus::OnRefreshUnderlordDisplay() {
    const CMsgMatchState* pMatchState = g_DACClientSimulation.m_pMatchState;
    if (!pMatchState || pMatchState->round_state() == ERoundState_Preparing)
        m_pUnderlordPortrait->RefreshPortraitAnimationActivity();
    return true;
}

bool CDAC_UI_UnderlordStatus::OnMatchStateChanged(const DACMatchStateChange_t& change) {
    if (change.m_New.m_eRoundPhase == EGameState_Playing)
        OnRefreshUnderlordDisplay();
    return true;
}

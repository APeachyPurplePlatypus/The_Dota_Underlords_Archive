// src: RTTI .?AVCDAC_UI_Hud_Tutorial@@ (handler of the event "DACMatchStateChanged", registered by client.dll:0x165c30); str
//      "GameStateChanged", "RoundStateChanged"
#define CLIENT_DLL
#include "dac_gamemessages.pb.h"
#include "include/cdac_ui_hud_tutorial.h"
#include "source2/client_dac_match_state.h"

// client.dll:0x166770 (281 B)
bool CDAC_UI_Hud_Tutorial::OnMatchStateChanged(const DACMatchStateChange_t& change) {
    if (change.m_Old.m_eRoundPhase != change.m_New.m_eRoundPhase)
        OnTutorialTrigger("GameStateChanged", EGameState_Name(static_cast<EGameState>(change.m_New.m_eRoundPhase)).c_str());
    if (change.m_Old.m_ePhaseStep != change.m_New.m_ePhaseStep)
        OnTutorialTrigger("RoundStateChanged", ERoundState_Name(static_cast<ERoundState>(change.m_New.m_ePhaseStep)).c_str());
    return true;
}

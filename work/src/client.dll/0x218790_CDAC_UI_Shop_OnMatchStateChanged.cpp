// src: RTTI .?AVCDAC_UI_Shop@@ (handler of "DACMatchStateChanged", registered by the constructor client.dll:0x211b00, 0x2120d9)
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_match_state.h"
#include "source2/client_ui_shop.h"
#include "source2/interfaces/ilocalize.h"

// client.dll:0x218790
bool CDAC_UI_Shop::OnMatchStateChanged(const DACMatchStateChange_t& change) {
    m_pGameStatePanel->SetDialogVariable("gameStateRound", change.m_New.m_nRound);
    m_pGameStatePanel->SetDialogVariable(
        "gameStateRoundPhase", g_pLocalize->Find(ERoundState_Name((ERoundState)change.m_New.m_ePhaseStep).c_str()));
    m_pGameStatePanel->SetDialogVariable(
        "gameStateGamePhase", g_pLocalize->Find(EGameState_Name((EGameState)change.m_New.m_eRoundPhase).c_str()));
    return true;
}

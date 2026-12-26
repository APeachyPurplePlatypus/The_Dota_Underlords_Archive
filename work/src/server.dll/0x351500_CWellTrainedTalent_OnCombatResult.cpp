// CWellTrainedTalent::OnCombatResult (slot 15 of CDAC_Talent; guess: name)
// src: RTTI .?AVCWellTrainedTalent@@; str "CDACPlayerState::GainHealth" (the player-state method expanded in it)
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_dac_talent.h"
#include "dac_gamemessages.pb.h"

// server.dll:0x351500. Heals the player after a decisive or flawless home win.
void CWellTrainedTalent::OnCombatResult()
{
    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(m_nPlayerSlot);
    if (!pPlayerState)
        return;

    if (pPlayerState->m_eCombatResult != ERoundCombatResult_HomeWin)
        return;
    if (pPlayerState->m_eVictoryLevel != ERoundVictoryLevel_HomeDecisive && pPlayerState->m_eVictoryLevel != ERoundVictoryLevel_HomeFlawless)
        return;

    pPlayerState->GainHealth(m_nHealAmount, 0);
}

// Talents that change the owning player's health
// src: RTTI .?AVCSoothingBalmTalent@@ (slot 15), .?AVCBloodPriceTalent@@ (slot 8);
//      str "CDACPlayerState::GainHealth" / "CDACPlayerState::TakeDamage" (the player-state methods expanded in them)
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_dac_talent.h"
#include "dac_gamemessages.pb.h"

// server.dll:0x34da30
void CSoothingBalmTalent::OnCombatResult()
{
    CDACPlayerState* pPlayerState = g_pDACGameRules->GetPlayerStateForModify(m_nPlayerSlot);
    if (!pPlayerState)
        return;

    if (pPlayerState->m_eCombatResult == ERoundCombatResult_HomeWin)
        pPlayerState->GainHealth(m_nHealAmount, 0);
}

// server.dll:0x34ea10
void CBloodPriceTalent::OnShopReroll(bool bPaidReroll)
{
    CDACGameRules* pGameRules = g_pDACGameRules;
    pGameRules->GetPlayerStateForModify(m_nPlayerSlot)->m_nRerollCost = 0;
    if (bPaidReroll)
        pGameRules->GetPlayerStateForModify(m_nPlayerSlot)->TakeDamage(m_nHealthCost, 0);
}

// src: disasm (server.dll:0x1c58d0..0x1c5a9b, 459 B, 6 CHAININFO chunks);
//      CDACPlayerState::m_vecItemChoiceRewards (+0x220), m_bHumanPlayer (+0x1e8),
//      CDACGameRules::m_vecPlayerStates (+0x3a8), m_bPaused (+0xb44), m_flPausedTimeRemaining (+0xb4c),
//      m_flStateEndTime (+0x17c), m_bEndWhenHumanPlayerDies (+0xb68),
//      m_nActionSequence (+0x2e8), m_bPendingUpdate (+0x4e8);
//      callee server.dll:0x329970;
//      guess - CDACGameRules::SelectItemChoiceReward.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_dac_gamerules_w20.h"

int32_t AddItemToPlayerState(CDACPlayerState* pPlayer, DACAbilityID_t unItemID); // src: server.dll:0x329970 (guess)

void CDACGameRules::SelectItemChoiceReward(PlayerSlot_t slot, int32_t nRewardID, int32_t nChoiceIndex)
{
    CDACPlayerState* pPlayer = GetPlayerStateForModify(slot);
    if (!pPlayer)
        return;

    if (!pPlayer->m_vecItemChoiceRewards.IsEmpty()) {
        const DACItemChoiceReward& reward = pPlayer->m_vecItemChoiceRewards[0];
        if (reward.m_nRewardID == nRewardID) {
            bool bConsume = true;
            if (nChoiceIndex >= 0) {
                if (nChoiceIndex >= reward.m_vecChoices.Count() ||
                    !reward.m_vecChoices[nChoiceIndex].m_bAvailable ||
                    AddItemToPlayerState(pPlayer, reward.m_vecChoices[nChoiceIndex].m_unItemID) == -1) {
                    bConsume = false;
                }
            }
            if (bConsume) {
                pPlayer->m_vecItemChoiceRewards.Remove(0);
            }
        }
    }

    if (m_bEndWhenHumanPlayerDies && pPlayer->m_bHumanPlayer) {
        m_bPendingUpdate = true;
        if (m_bPaused) {
            float flCurTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
            m_flStateEndTime = flCurTime + m_flPausedTimeRemaining;
            m_flPausedTimeRemaining = 0.0f;
            m_bPaused = false;
        }
        ++m_nActionSequence;
    }
}

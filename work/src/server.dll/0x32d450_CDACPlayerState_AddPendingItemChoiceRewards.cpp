// src: disasm; str "Had %u pending combat item choice rewards during save" names the list at +0x410
#include "source2/server_gamemodes.h"
#include "source2/server_dac_talent.h"

// server.dll:0x32d450 (272 B)
void CDACPlayerState::AddPendingItemChoiceRewards()
{
    for (CDAC_Talent* pTalent : m_vecTalents)
        pTalent->OnCombatResult();
    m_vecItemChoiceRewards.AddVectorToTail(m_vecPendingCombatItemChoiceRewards);
    m_vecPendingCombatItemChoiceRewards.RemoveAll();
}

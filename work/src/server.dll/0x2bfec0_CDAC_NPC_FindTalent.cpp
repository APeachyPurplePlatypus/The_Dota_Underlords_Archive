// src: callers pass talent names ("jull_talent_02", "enno_talent_03", "did_you_see_that_talent"); CMsgRoundCombat player_player_slot and the
//      oneof opponent; schema CDACPlayerState::m_vecTalents
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_entities.h"
#include "source2/server_dac_talent.h"
#include "include/dac_combat_player_of_unit.h"

// src: a function of its own in the Linux build (libserver.so 0xb69a20), called there by the function below (0xcd2580). guess: name
inline CDAC_Talent* FindTalentByName(const CDACPlayerState* pPlayer, CUtlString strTalentName)
{
    if (!pPlayer)
        return nullptr;
    if (strTalentName.IsEmpty())
        return nullptr;
    for (CDAC_Talent* pTalent : pPlayer->m_vecTalents) {
        if (pTalent->m_pDef && strTalentName.IsEqual_CaseInsensitive(pTalent->m_pDef->m_strTalentName.Get()))
            return pTalent;
    }
    return nullptr;
}
// server.dll:0x2bfec0 (378 B)
CDAC_Talent* DAC_FindUnitTalent(CDAC_NPC* pUnit, const char* pszTalentName)
{
    return FindTalentByName(GetPlayerStateOfUnit(pUnit), pszTalentName);
}

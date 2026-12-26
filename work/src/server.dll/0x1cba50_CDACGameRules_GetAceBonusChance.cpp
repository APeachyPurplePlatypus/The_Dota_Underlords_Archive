// src: RTTI (.?AVCDACGameRules@@, server.dll:0x1cba50..0x1cbbfa, 426 B, 3 CHAININFO chunks);
//      guess - GetAceBonusChance method name, DACAceEffect_t struct and member names.

#include <stddef.h>
#include <stdint.h>

#include "source2/dac_game_manager.h"
#include "source2/server_entities.h"
#include "source2/server_gamemodes.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"

struct DACAceEffect_t {
    float m_flBonusChance;         // +0x00
    int32_t m_nTier;               // +0x04
    int32_t m_eKeyword;            // +0x08
    CUtlString m_strName;          // +0x10
    CUtlString m_strDescription;   // +0x18
};
static_assert(sizeof(DACAceEffect_t) == 0x20, "DACAceEffect_t size");

class CDACGameRules : public CGameRules, public IDACGameManager::IChangeHandler {
public:
    float GetAceBonusChance(const CDACPlayerState* pPlayer, uint32_t unUnitID) const;

    CUtlMap<uint32_t, DACAceEffect_t, int, CDefLess<uint32_t>> m_mapAceEffects; // +0x98
};
static_assert(offsetof(CDACGameRules, m_mapAceEffects) == 0x98, "CDACGameRules::m_mapAceEffects");

float CDACGameRules::GetAceBonusChance(const CDACPlayerState* pPlayer, uint32_t unUnitID) const
{
    if (m_mapAceEffects.FindKey(unUnitID) == m_mapAceEffects.InvalidIndex())
        return 0.0f;

    DACAceEffect_t effect = m_mapAceEffects.Element(m_mapAceEffects.FindKey(unUnitID));
    if (effect.m_eKeyword != 0 && g_pDACGameManager->FindSynergyDefinition(effect.m_eKeyword)) {
        for (const DACTeamKeywordState_t& synergy : pPlayer->m_vecAllSynergies) {
            if (effect.m_eKeyword == synergy.m_eKeyword) {
                return synergy.m_nLevel >= 1 ? effect.m_flBonusChance : 0.0f;
            }
        }
    }
    return 0.0f;
}

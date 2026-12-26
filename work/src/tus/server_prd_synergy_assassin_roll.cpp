// src: RTTI CDAC_Modifier_Synergy_Assassin (server.dll:0x33b010, 3 chunks, 483 B);
//      mac552 RollPseudoRandomPercentage (id 0x3b).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#include "../server.dll/include/server_prd_ltcg_helper.h"
#include "../server.dll/include/i2_dac_modifier_synergy.h"

// guess: zero-based synergy level lookup (GetSynergyLevelValue in dac_modifier_events.h subtracts 1;
//        0x33b010 receives the 0-based synergy tier index directly).
inline int32_t GetSynergyTierValue(const CUtlVector<int32_t>& vecValues, int32_t nIndex)
{
    if (vecValues.Count() == 0)
        return 0;
    nIndex = (nIndex < vecValues.Count() - 1) ? nIndex : (vecValues.Count() - 1);
    if (nIndex < 0)
        return vecValues[0];
    return vecValues[nIndex];
}

class CDAC_Modifier_Synergy_Assassin : public CDAC_Modifier_Synergy {
public:
    // guess: method name (rolls assassin synergy crit using PRD id 0x3b and returns crit damage pct for tier).
    int32_t RollCritDamage(int32_t nTierIndex); // src: server.dll:0x33b010 (483 B, 3 chunks)

    CUtlVector<int32_t> m_vecCritChance; // +0x850
    CUtlVector<int32_t> m_vecCritDamage; // +0x868
};
static_assert(offsetof(CDAC_Modifier_Synergy_Assassin, m_vecCritChance) == 0x850, "CDAC_Modifier_Synergy_Assassin::m_vecCritChance");
static_assert(offsetof(CDAC_Modifier_Synergy_Assassin, m_vecCritDamage) == 0x868, "CDAC_Modifier_Synergy_Assassin::m_vecCritDamage");

int32_t CDAC_Modifier_Synergy_Assassin::RollCritDamage(int32_t nTierIndex)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    int32_t nChance = GetSynergyTierValue(m_vecCritChance, nTierIndex);
    if (RollPseudoRandomPercentage(nChance, 0x3b, pParent))
        return GetSynergyTierValue(m_vecCritDamage, nTierIndex);
    return 0;
}

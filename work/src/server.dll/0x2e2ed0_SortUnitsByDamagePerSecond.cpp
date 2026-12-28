// Orders the units of a bot by the damage that they deal in a second, the strongest first.
// src: disasm server.dll:0x2e2ed0; schema CDACUnitState, DACUnitDef::m_vecAttackRate, m_vecDamageMin, m_vecDamageMax
#include "source2/dac_definitions.h"
#include "source2/dac_unit_state.h"

const float MIN_ATTACK_RATE = 0.0001f; // guess: name

// guess: name; the same expansion as in server.dll:0x37eb90
template <typename T>
static inline T GetValueForRank(const CUtlVector<T>& vecValues, int32_t nRank)
{
    int32_t nIndex = nRank - 1;
    if (vecValues.Count() == 0)
        return static_cast<T>(0);
    nIndex = (nIndex < vecValues.Count() - 1) ? nIndex : (vecValues.Count() - 1);
    if (nIndex < 0)
        return vecValues[0];
    return vecValues[nIndex];
}

struct SortUnitByDamagePerSecond { // guess: name
    bool operator()(const CDACUnitState* pA, const CDACUnitState* pB) const;
};

// server.dll:0x2e2ed0 (449 B)
bool SortUnitByDamagePerSecond::operator()(const CDACUnitState* pA, const CDACUnitState* pB) const
{
    const DACUnitDef* pDefA = pA->m_pUnitDef;
    float flAttackRateA = GetValueForRank(pDefA->m_vecAttackRate, pA->m_nRank);
    if (flAttackRateA <= 0.0f)
        flAttackRateA = MIN_ATTACK_RATE;
    const int32_t nDamageMinA = GetValueForRank(pDefA->m_vecDamageMin, pA->m_nRank);
    const int32_t nDamageMaxA = GetValueForRank(pDefA->m_vecDamageMax, pA->m_nRank);

    const DACUnitDef* pDefB = pB->m_pUnitDef;
    float flAttackRateB = GetValueForRank(pDefB->m_vecAttackRate, pB->m_nRank);
    if (flAttackRateB <= 0.0f)
        flAttackRateB = MIN_ATTACK_RATE;
    const int32_t nDamageMinB = GetValueForRank(pDefB->m_vecDamageMin, pB->m_nRank);
    const int32_t nDamageMaxB = GetValueForRank(pDefB->m_vecDamageMax, pB->m_nRank);

    return static_cast<float>(nDamageMinA + nDamageMaxA) * 0.5f / flAttackRateA
        > static_cast<float>(nDamageMinB + nDamageMaxB) * 0.5f / flAttackRateB;
}

// src: disasm (server.dll:0x37fa00 std::_Med3_unchecked for CDACUnitState* sorted by attack rate ascending),
//      schema CDACUnitState, DACUnitDef::m_vecAttackRate (+0x150)

#include <algorithm>
#include "source2/dac_definitions.h"
#include "source2/dac_unit_state.h"

// src: guess - per-rank stat lookup from DACUnitDef CUtlVector (1-based rank)
template <typename T>
static inline T GetValueForRank(const CUtlVector<T>& vecValues, int32_t nRank) {
    int32_t nIdx = nRank - 1;
    if (vecValues.Count() == 0) {
        return static_cast<T>(0);
    }
    int32_t nMax = vecValues.Count() - 1;
    const int32_t& rIdx = (nIdx >= nMax) ? nMax : nIdx;
    if (rIdx < 0) {
        return vecValues[0];
    }
    return vecValues[rIdx];
}

struct SortUnitByAttackRateAsc {
    bool operator()(const CDACUnitState* pA, const CDACUnitState* pB) const {
        return GetValueForRank(pA->m_pUnitDef->m_vecAttackRate, pA->m_nRank) <
               GetValueForRank(pB->m_pUnitDef->m_vecAttackRate, pB->m_nRank);
    }
};

// src: guess - instantiates std::_Med3_unchecked for CDACUnitState* sorted by attack rate ascending
void SortUnitsByAttackRate(CDACUnitState** pFirst, CDACUnitState** pLast) {
    std::sort(pFirst, pLast, SortUnitByAttackRateAsc());
}

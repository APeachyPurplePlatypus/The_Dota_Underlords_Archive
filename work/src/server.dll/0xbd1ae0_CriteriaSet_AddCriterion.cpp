// src: guess - rr2::CCriteriaSet::AddCriterion (symbol overload, server.dll:0xbd1ae0;
//      companion to 0xbd8cb0_CEvaluator_EvaluateQuery.cpp and 0xbd2de0_ResponseRules_CriteriaSort.cpp).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlsymbol.h"
#include "source2/tier1/utlvector.h"

namespace rr2 {

struct CriterionFact_t {
    CUtlSymbol m_symName; // +0x00
    int32_t m_nValue;     // +0x04
    union {
        float m_flValue;       // +0x08
        uint32_t m_nFloatBits; // +0x08
    };
};
static_assert(sizeof(CriterionFact_t) == 0x0c, "CriterionFact_t size");

struct IEvalBackend;

class CCriteriaSet {
public:
    void AddCriterion(const CUtlSymbol& symName, const CUtlSymbol& symValue);

    CUtlVector<CriterionFact_t> m_Entries; // +0x00
    IEvalBackend* m_pBackend;              // +0x18
    bool m_bSorted;                        // +0x20
};
static_assert(offsetof(CCriteriaSet, m_bSorted) == 0x20, "CCriteriaSet::m_bSorted");

// server.dll:0xbd1ae0
void CCriteriaSet::AddCriterion(const CUtlSymbol& symName, const CUtlSymbol& symValue) {
    CriterionFact_t fact;
    fact.m_symName = symName;
    fact.m_nValue = static_cast<UtlSymId_t>(symValue);
    fact.m_nFloatBits = 0x7fbfffffu;
    m_Entries.AddToTail(fact);
    m_bSorted = false;
}

} // namespace rr2

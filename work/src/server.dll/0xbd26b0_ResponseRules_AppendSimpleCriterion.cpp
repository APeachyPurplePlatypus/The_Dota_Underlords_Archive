// src: guess - append a simple criterion to one of two response rule groups (server.dll:0xbd26b0).
#include "source2/tier1/utlsymbol.h"
#include "source2/tier1/utlmemory_conservative.h"

namespace rr2 {

struct CriterionRange {
    float m_flMin;
    float m_flMax;
};

struct SimpleCriterion {
    CUtlSymbol m_nCriterion;
    float m_flWeight;
    uint8_t m_bIsSymbol : 1;
    uint8_t m_bNegated : 1;
    union {
        float m_flValue;
        CriterionRange m_Range;
    };
};

static_assert(sizeof(SimpleCriterion) == 20, "simple criterion size");

template <class T>
using CriteriaVector = CUtlVector<T, CUtlMemoryConservative<T>>;

struct CriteriaGroup {
    CriteriaVector<SimpleCriterion> m_Simple;
    CriteriaVector<struct CriteriaComplexEntry_t> m_Complex;
};
static_assert(sizeof(CriteriaGroup) == 32, "criteria group stride");

class CResponseRule {
    void* m_pOwner;
    CriteriaGroup* m_pGroups;

public:
    void AppendSimpleCriterion(const SimpleCriterion& criterion, bool useFirstGroup);
};

void CResponseRule::AppendSimpleCriterion(const SimpleCriterion& criterion, bool useFirstGroup) {
    auto& entries = useFirstGroup ? m_pGroups[0].m_Simple : m_pGroups[1].m_Simple;
    const int index = entries.Count();
    if (entries.Count() == entries.NumAllocated())
        entries.m_Memory.Grow();
    ++entries.m_Size;
    entries[index] = criterion;
}

} // namespace rr2

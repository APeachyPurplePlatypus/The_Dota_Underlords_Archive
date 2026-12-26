// src: public Source SDK 2013 responserules/runtime/criteriaset.cpp CriteriaSet::RemoveCriteria;
//      server.dll:0xbd61a0 (295 B, 3-chunk; next to CResponseCriteriaSet::Merge and RemoveRebalance).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/response_criteria_set.h"

namespace rr2 {
extern CUtlSymbolTable* g_pResponseCriteriaSymbols; // src: server.dll:0x125a5a8
}

inline int CResponseCriteriaSet::FindCriterionIndex(CUtlSymbol criterion) const {
    CritEntry_t search;
    search.weight = 0.0f;
    search.criterion = criterion;
    search.value[0] = 0;
    int idx = m_Lookup.Find(search);
    return (idx == m_Lookup.InvalidIndex()) ? -1 : idx;
}

inline int CResponseCriteriaSet::FindCriterionIndex(const char* name) const {
    CUtlSymbol criterion = rr2::g_pResponseCriteriaSymbols->AddString(name);
    return FindCriterionIndex(criterion);
}

class CResponseCriteriaSetRemove : public CResponseCriteriaSet {
public:
    void RemoveCriteria(const char* criteria);
};

void CResponseCriteriaSetRemove::RemoveCriteria(const char* criteria) {
    int idx = FindCriterionIndex(criteria);
    if (idx == -1) {
        return;
    }
    if (criteria[0] == '$') {
        m_nNumPrefixedContexts = (m_nNumPrefixedContexts - 1 >= 0) ? (m_nNumPrefixedContexts - 1) : 0;
    }
    m_Lookup.RemoveAt(static_cast<short>(idx));
}

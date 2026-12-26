// src: public Source SDK 2013 criteriaset.cpp CriteriaSet::FindCriterionIndex (same body); server.dll:0xbd4ed0, called with
//      "Subject" after AppendCriteria( "From" ) (server.dll:0x7ad275).
#include "source2/response_criteria_set.h"

namespace rr2 {
extern CUtlSymbolTable* g_pResponseCriteriaSymbols; // src: server.dll:0x125a5a8 (SDK CriteriaSet::sm_CriteriaSymbols)
}

inline int CResponseCriteriaSet::FindCriterionIndex(CUtlSymbol criterion) const {
    CritEntry_t search;
    search.weight = 0.0f;
    search.criterion = criterion;
    search.value[0] = 0;
    int idx = m_Lookup.Find(search);
    return (idx == m_Lookup.InvalidIndex()) ? -1 : idx;
}

// server.dll:0xbd4ed0
int CResponseCriteriaSet::FindCriterionIndex(const char* name) const {
    CUtlSymbol criterion = rr2::g_pResponseCriteriaSymbols->AddString(name);
    return FindCriterionIndex(criterion);
}

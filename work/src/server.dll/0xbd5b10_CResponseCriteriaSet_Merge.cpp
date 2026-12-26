// src: public Source SDK 2013 responserules/runtime/criteriaset.cpp CriteriaSet::Merge(const CriteriaSet*);
//      server.dll:0xbd5b10 (329 B, 5-chunk; next to CResponseCriteriaSet::Merge(const char*) at 0xbd58b0).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/response_criteria_set.h"

class CResponseCriteriaSetMerge : public CResponseCriteriaSet {
public:
    int GetCount() const { return m_Lookup.Count(); }

    CUtlSymbol GetNameSymbol(int index) const {
        if (index < 0 || index >= static_cast<int>(m_Lookup.Count())) {
            return CUtlSymbol();
        }
        return m_Lookup.Element(static_cast<short>(index)).criterion;
    }

    const char* GetValue(int index) const {
        if (index < 0 || index >= static_cast<int>(m_Lookup.Count())) {
            return "";
        }
        return m_Lookup.Element(static_cast<short>(index)).value;
    }

    float GetWeight(int index) const {
        if (index < 0 || index >= static_cast<int>(m_Lookup.Count())) {
            return 1.0f;
        }
        return m_Lookup.Element(static_cast<short>(index)).weight;
    }

    void Merge(const CResponseCriteriaSetMerge* other);
};

void CResponseCriteriaSetMerge::Merge(const CResponseCriteriaSetMerge* other) {
    if (!other) {
        return;
    }

    int count = other->GetCount();
    m_Lookup.m_Elements.EnsureCapacity(m_Lookup.Count() + count);
    for (int i = 0; i < count; i++) {
        AppendCriteria(other->GetNameSymbol(i), other->GetValue(i), other->GetWeight(i));
    }
}

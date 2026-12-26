#pragma once
// src: server.dll:0x44db50..0x44dbb6 (CUtlVector<uint64_t>::operator=, 102 B, 3 CHAININFO chunks)
// Standalone Source 2 Tier 1 CUtlVector assignment extension (inherits frozen tier1/utlvector.h read-only).

#include "utlvector.h"

template <class T, class A = CUtlMemory<T, int>>
class CUtlVectorAssignable : public CUtlVector<T, A> {
public:
    void SetCount(int count) {
        int delta = count - this->m_Size;
        if (delta > 0) {
            this->GrowVector(delta);
        } else if (delta < 0) {
            this->m_Size = count;
        }
    }

    void CopyFrom(const CUtlVectorAssignable<T, A>& other);
    CUtlVectorAssignable<T, A>& operator=(const CUtlVectorAssignable<T, A>& other);
};

template <class T, class A>
void CUtlVectorAssignable<T, A>::CopyFrom(const CUtlVectorAssignable<T, A>& other) {
    if (&other == this) {
        return;
    }
    int n = other.m_Size;
    SetCount(n);
    for (int i = 0; i < n; ++i) {
        this->m_Memory[i] = other.m_Memory[i];
    }
}

template <class T, class A>
CUtlVectorAssignable<T, A>& CUtlVectorAssignable<T, A>::operator=(const CUtlVectorAssignable<T, A>& other) {
    if (&other == this) {
        return *this;
    }
    int n = other.m_Size;
    SetCount(n);
    for (int i = 0; i < n; ++i) {
        this->m_Memory[i] = other.m_Memory[i];
    }
    return *this;
}

// src: guess - CUtlVector<T>::AddToTail(const T&) instantiations (batch 15)
// Real Source 2 CUtlVector<T>(const CUtlVector<T>&) delegates to operator= (self-assignment guard);
// the shared work/include/source2/tier1/utlvector.h copy ctor calls CopyFrom() without that guard.
#include <cstdint>
#include <cstring>
#include "source2/tier1/utlvector.h"
#include "source2/econ_item_definition_index.h"

struct B15Elem16 {
    uint64_t m_a;
    uint64_t m_b;
};
static_assert(sizeof(B15Elem16) == 16, "B15Elem16 size");

extern template int CUtlVector<int>::InsertMultipleBefore(int elem, int num); // src: server.dll:0xc3150
extern template int CUtlVector<B15Elem16>::InsertMultipleBefore(int elem, int num);

template <class T>
struct CUtlVectorAssignCopy : public CUtlVector<T> {
    CUtlVectorAssignCopy() = default;
    CUtlVectorAssignCopy(const CUtlVectorAssignCopy& other) {
        static_cast<CUtlVector<T>&>(*this) = other;
    }
};

template <class T>
struct B15KeyVec32 {
    uint64_t m_nKey;
    CUtlVectorAssignCopy<T> m_Values;
};
static_assert(sizeof(B15KeyVec32<int>) == 32, "B15KeyVec32 size");

struct B15KeyVec40 {
    uint64_t m_nKeyA;
    uint64_t m_nKeyB;
    CUtlVectorAssignCopy<B15Elem16> m_Values;
};
static_assert(sizeof(B15KeyVec40) == 40, "B15KeyVec40 size");

template int CUtlVector<B15KeyVec32<int>>::AddToTail(const B15KeyVec32<int>& src); // server.dll:0x200f60
template int CUtlVector<B15KeyVec40>::AddToTail(const B15KeyVec40& src);

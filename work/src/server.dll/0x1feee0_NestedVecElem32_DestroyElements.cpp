// src: guess - destroys inner CUtlVector<Elem32_t> elements of a CUtlVector<CUtlVector<Elem32_t>> (3 chunks, 307 B)
//   server.dll @ 0x1feee0 (23B) + 0x1feef7 (276B) + 0x1ff00b (8B)
#include "source2/tier1/utlvector.h"

struct VecElem32_t {
    uint64_t m_uKey;                // +0x00
    CUtlVector<uint64_t> m_vecIds;  // +0x08
};
static_assert(sizeof(VecElem32_t) == 0x20, "VecElem32_t size");

struct NestedVecElem32_t {
    CUtlVector<CUtlVector<VecElem32_t>> m_vec;
    void DestroyElements();
};

void NestedVecElem32_t::DestroyElements() {
    int nCount = m_vec.Count();
    for (int i = 0; i < nCount; ++i) {
        m_vec[i].Purge();
    }
}

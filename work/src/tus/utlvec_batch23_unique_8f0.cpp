// src: guess - AddUnique helper on CUtlVector<uint64_t> (client.dll:0x263f30)
#include <cstdint>
#include "source2/tier1/utlvector.h"

class CUniquePtrVecHost8F0 {
public:
    uint64_t m_headerData[0x8f0 / 8];
    CUtlVector<uint64_t> m_vecItems;

    void AddUnique(uint64_t uItem) {
        if (m_vecItems.Find(uItem) == -1)
            m_vecItems.AddToTail(uItem);
    }
};

void ForceAddUnique8F0(CUniquePtrVecHost8F0* p, uint64_t u) { p->AddUnique(u); }
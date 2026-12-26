// src: guess - AddUnique helper on CUtlVector<uint64_t> (server.dll:0x741ab0, client.dll:0x700c80)
#include <cstdint>
#include "source2/tier1/utlvector.h"

class CUniquePtrVecHost {
public:
    uint64_t m_headerData[0x20a0 / 8];
    CUtlVector<uint64_t> m_vecItems;

    void AddUnique(uint64_t uItem) {
        if (m_vecItems.Find(uItem) < 0)
            m_vecItems.AddToTail(uItem);
    }
};

void ForceAddUnique(CUniquePtrVecHost* p, uint64_t u) { p->AddUnique(u); }
// src: disasm client.dll:0xa38040 (98 B), server.dll:0xb03180 (98 B, twin).
// src: guess - AddUniquePtr (searches CUtlVector at +0x198 and appends pointer if absent).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

struct CSimplePtrVector {
    int32_t m_Size;
    void** m_pMemory;

    void AddToTail(void* const& src); // src: client.dll:0x0b97f0

    int Find(void* const& src) const {
        for (int i = 0; i < m_Size; ++i) {
            if (m_pMemory[i] == src) {
                return i;
            }
        }
        return -1;
    }
};

class CPtrVecOwner {
public:
    uint8_t m_aHead[0x198]; // RULE-EXCEPTION: filler-member, opaque fields before m_Vec (+0x198)
    CSimplePtrVector m_Vec; // +0x198

    void AddUniquePtr(void* pItem); // src: guess - client.dll:0xa38040
};
static_assert(offsetof(CPtrVecOwner, m_Vec) == 0x198, "m_Vec offset");

// client.dll:0xa38040 (98 B), server.dll:0xb03180 (98 B)
void CPtrVecOwner::AddUniquePtr(void* pItem) {
    if (m_Vec.Find(pItem) == -1) {
        m_Vec.AddToTail(pItem);
    }
}

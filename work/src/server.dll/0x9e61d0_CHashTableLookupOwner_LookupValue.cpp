// src: RTTI (server.dll:0x9e61d0, CUtlHashtable<uint32_t, void*> lookup with HashIntConventional)
#include <stddef.h>
#include <stdint.h>

static inline uint32_t HashIntConventional(uint32_t n) {
    n = (n + 0x7ed55d16u) + (n << 12);
    n = (n ^ 0xc761c23cu) ^ (n >> 19);
    n = (n + 0x165667b1u) + (n << 5);
    n = (n + 0xd3a2646cu) ^ (n << 9);
    n = (n + 0xfd7046c5u) + (n << 3);
    n = (n ^ 0xb55a4f09u) ^ (n >> 16);
    return n;
}

#pragma pack(push, 4)
struct CHashEntry20 {
    uint32_t m_nFlagsAndHash; // +0x00
    uint32_t m_nKey;          // +0x04
    uint32_t m_nReserved;     // +0x08
    void* m_pValue;           // +0x0c (stride 0x14)
};
#pragma pack(pop)
static_assert(sizeof(CHashEntry20) == 0x14, "CHashEntry20 size");
static_assert(offsetof(CHashEntry20, m_pValue) == 0x0c, "m_pValue offset");

struct CHashKeySource {
    uint8_t m_aPrefix[0x78];
    uint32_t m_nKeyId; // +0x78
};

class CHashTableLookupOwner {
public:
    uint8_t m_aPrefixFields[0x38];
    CHashEntry20* m_pEntries; // +0x38
    int32_t m_nCapacity;      // +0x40
    int32_t m_nGrowth;        // +0x44
    int32_t m_nCount;         // +0x48

    static inline uint32_t SlotFromHash(uint32_t nFlagsAndHash, uint32_t nMask) {
        return (nFlagsAndHash & nMask) | static_cast<uint32_t>(static_cast<int32_t>(nFlagsAndHash) >> 31);
    }

    int32_t FindEntry(uint32_t nKey) const {
        uint32_t nHash = HashIntConventional(nKey);
        if (m_nCount == 0)
            return -1;
        uint32_t nMask = static_cast<uint32_t>(m_nCapacity - 1);
        uint32_t nHome = nHash & nMask;
        uint32_t nCur = nHome;
        if (SlotFromHash(m_pEntries[nHome].m_nFlagsAndHash, nMask) != nHome)
            return -1;
        for (;;) {
            const CHashEntry20& e = m_pEntries[nCur];
            uint32_t fh = e.m_nFlagsAndHash;
            if (SlotFromHash(fh, nMask) == nHome) {
                if (((fh ^ nHash) & 0x3fffffffu) == 0 && e.m_nKey == nKey)
                    return static_cast<int32_t>(nCur);
                if ((fh & 0x40000000u) != 0)
                    return -1;
            }
            nCur = (nCur + 1u) & nMask;
        }
    }

    void* LookupValue(const CHashKeySource* pKeySource);
};

void* CHashTableLookupOwner::LookupValue(const CHashKeySource* pKeySource) {
    int32_t idx = FindEntry(pKeySource->m_nKeyId);
    if (idx == -1)
        return nullptr;
    void** ppVal = &m_pEntries[idx].m_pValue;
    if (!ppVal)
        return nullptr;
    return *ppVal;
}

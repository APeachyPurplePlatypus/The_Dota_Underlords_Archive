// src: guess - CUtlHashtable<CUtlString, empty_t>::DoLookup returning previous chain index
//      (client.dll:0x6d6710, 264 B).
//      Matches public Source SDK tier1/utlhashtable.h layout (cf. work/include/source2/tier1/utlhashtable.h).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct StrKeyRef_t {
    const char* m_pString;
    const char* Get() const { return m_pString ? m_pString : ""; }
};

#pragma pack(push, 4)
struct UtlHashStrEntry_t {
    uint32_t m_nFlagsAndHash; // +0x00
    StrKeyRef_t m_Key;        // +0x04
};
#pragma pack(pop)
static_assert(sizeof(UtlHashStrEntry_t) == 0x0c, "UtlHashStrEntry_t size");

class CUtlHashStrTable {
public:
    UtlHashStrEntry_t* m_pMemory; // +0x00
    int32_t m_nAllocationCount;   // +0x08
    int32_t m_nGrowSize;          // +0x0c
    int32_t m_nCount;             // +0x10

    // src: guess - DoLookup with optional outPrev chain index (client.dll:0x6d6710, 264 B)
    int DoLookup(const StrKeyRef_t& key, uint32_t hash, int* pPrev) const;
};
static_assert(offsetof(CUtlHashStrTable, m_nAllocationCount) == 0x08, "m_nAllocationCount");
static_assert(offsetof(CUtlHashStrTable, m_nCount) == 0x10, "m_nCount");

// client.dll:0x6d6710 (264 B)
int CUtlHashStrTable::DoLookup(const StrKeyRef_t& key, uint32_t hash, int* pPrev) const {
    if (m_nCount == 0) {
        return -1;
    }
    uint32_t mask = static_cast<uint32_t>(m_nAllocationCount - 1);
    UtlHashStrEntry_t* pTable = m_pMemory;
    uint32_t home = hash & mask;
    uint32_t slot = home;
    uint32_t first = pTable[home].m_nFlagsAndHash;
    if (((first & mask) | static_cast<uint32_t>(static_cast<int32_t>(first) >> 31)) != home) {
        return -1;
    }
    int prev = -1;
    while (true) {
        UtlHashStrEntry_t& entry = pTable[slot];
        uint32_t f = entry.m_nFlagsAndHash;
        if (((f & mask) | static_cast<uint32_t>(static_cast<int32_t>(f) >> 31)) == home) {
            if (((f ^ hash) & 0x3FFFFFFFu) == 0 && strcmp(entry.m_Key.Get(), key.Get()) == 0) {
                if (pPrev) {
                    *pPrev = prev;
                }
                return static_cast<int>(slot);
            }
            if ((f & 0x40000000u) != 0) {
                return -1;
            }
            prev = static_cast<int>(slot);
        }
        slot = (slot + 1) & mask;
    }
}

// src: str (neighbor `CFieldPath::Path_SetCount`, `public/tier2/fieldpath.h`);
//      public SDK tier1/utlhashtable.h (CUtlStableHashtable::DoLookup with pPreviousInChain).
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>

typedef unsigned int UtlHashHandle_t;

struct CFieldPath {
    union {
        uint16_t* m_pHeap;
        uint16_t m_aInline[8];
    };                   // +0x00..+0x0f
    int16_t m_nCount;    // +0x10
    bool m_bHeap;        // +0x12

    int Count() const { return m_nCount; }

    const uint16_t* Elements() const {
        const uint16_t* p = m_aInline;
        if (m_bHeap) {
            p = m_pHeap;
        }
        return p;
    }

    bool operator==(const CFieldPath& other) const {
        if (this == &other) {
            return true;
        }
        int nOtherCount = other.Count();
        if (nOtherCount != Count()) {
            return false;
        }
        if (nOtherCount <= 0) {
            return true;
        }
        const uint16_t* pA = Elements();
        const uint16_t* pB = other.Elements();
        for (int i = 0; i < m_nCount; ++i) {
            if (pA[i] != pB[i]) {
                return false;
            }
        }
        return true;
    }
};
static_assert(offsetof(CFieldPath, m_nCount) == 0x10, "CFieldPath::m_nCount");
static_assert(offsetof(CFieldPath, m_bHeap) == 0x12, "CFieldPath::m_bHeap");
static_assert(sizeof(CFieldPath) == 0x18, "CFieldPath size");

struct CFieldPathHashEntry {
    enum {
        FLAG_FREE = 0x80000000,
        FLAG_LAST = 0x40000000,
        MASK_HASH = 0x3FFFFFFF
    };

    int32_t m_nFlagsAndHash; // +0x00
    uint32_t m_nDataIndex;   // +0x04

    uint32_t IdealIndex(uint32_t nSlotMask) const {
        return (static_cast<uint32_t>(m_nFlagsAndHash) & nSlotMask) | static_cast<uint32_t>(m_nFlagsAndHash >> 31);
    }
};
static_assert(sizeof(CFieldPathHashEntry) == 8, "CFieldPathHashEntry size");

struct CFieldPathListNode {
    CFieldPath m_Key;    // +0x00..+0x17
    int32_t m_iPrevious; // +0x18
    int32_t m_iNext;     // +0x1c
};
static_assert(sizeof(CFieldPathListNode) == 0x20, "CFieldPathListNode size");

class CFieldPathStableHashtable {
public:
    CFieldPathHashEntry* m_pTable;  // +0x00
    int m_nAllocationCount;         // +0x08
    int m_nGrowSize;                // +0x0c
    int m_nUsed;                    // +0x10
    int m_nMinSize;                 // +0x14
    bool m_bSizeLocked;             // +0x18
    CFieldPathListNode* m_pData;    // +0x20

    UtlHashHandle_t DoLookup(const CFieldPath& x, unsigned int h, UtlHashHandle_t* pPreviousInChain) const;
};
static_assert(offsetof(CFieldPathStableHashtable, m_nUsed) == 0x10, "m_nUsed");
static_assert(offsetof(CFieldPathStableHashtable, m_pData) == 0x20, "m_pData");

// server.dll:0xbfe830 (298 B)
UtlHashHandle_t CFieldPathStableHashtable::DoLookup(const CFieldPath& x, unsigned int h, UtlHashHandle_t* pPreviousInChain) const {
    if (m_nUsed == 0) {
        return static_cast<UtlHashHandle_t>(-1);
    }

    const CFieldPathHashEntry* pTable = m_pTable;
    unsigned int nSlotMask = static_cast<unsigned int>(m_nAllocationCount - 1);
    unsigned int nChainId = h & nSlotMask;
    unsigned int nIdx = nChainId;
    if (pTable[nIdx].IdealIndex(nSlotMask) != nChainId) {
        return static_cast<UtlHashHandle_t>(-1);
    }

    UtlHashHandle_t nPrev = static_cast<UtlHashHandle_t>(-1);
    while (true) {
        if (pTable[nIdx].IdealIndex(nSlotMask) == nChainId) {
            if (((pTable[nIdx].m_nFlagsAndHash ^ h) & CFieldPathHashEntry::MASK_HASH) == 0 &&
                m_pData[pTable[nIdx].m_nDataIndex].m_Key == x) {
                if (pPreviousInChain) {
                    *pPreviousInChain = nPrev;
                }
                return static_cast<UtlHashHandle_t>(nIdx);
            }

            if (pTable[nIdx].m_nFlagsAndHash & CFieldPathHashEntry::FLAG_LAST) {
                return static_cast<UtlHashHandle_t>(-1);
            }

            nPrev = static_cast<UtlHashHandle_t>(nIdx);
        }
        nIdx = (nIdx + 1) & nSlotMask;
    }
}

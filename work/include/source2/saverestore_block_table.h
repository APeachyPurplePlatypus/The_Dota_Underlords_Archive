#pragma once
// src: disasm server.dll:0x76e980 / client.dll:0x721ca0 (~CSaveBlockTableEntry, 5ch 294 B x2);
//      called by CSaveContextMap cleanup (server.dll:0x76c601, operator delete size 0xa8);
//      reads frozen source2/entity2saverestore.h & source2/tier1/kv3.h read-only.
// Source 2 SaveRestore block table entry & section hash-table cleanup.

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "source2/entity2saverestore.h"
#include "source2/tier1/kv3.h"

// src: server.dll:0x76ea13..0x76ea3b (0x10-byte section entry inside CSaveBlockTableEntry::m_vecSections)
struct CSaveSectionEntry {
    CUtlStringSave m_sName; // +0x00 src: server.dll:0x76ea27
    int64_t m_nOffset;      // +0x08
};
static_assert(sizeof(CSaveSectionEntry) == 0x10, "CSaveSectionEntry size");

// src: server.dll:0x76e9bb..0x76e9db (0x0c-byte open-addressed hash slot)
struct CSaveSectionHashSlot {
    int32_t m_nKeyHash;     // +0x00 (high bit set 0x80000000 = empty)
    int32_t m_nSectionIdx;  // +0x04
    int32_t m_nNextProbe;   // +0x08
};
static_assert(sizeof(CSaveSectionHashSlot) == 0x0c, "CSaveSectionHashSlot size");

// src: server.dll:0x76e9a1..0x76ea09 (0x20-byte hash table embedded at +0x18)
struct CSaveSectionHashTable {
    CSaveSectionHashSlot* m_pBuckets; // +0x00 (+0x18) src: server.dll:0x76e9af
    int32_t m_nBucketCount;           // +0x08 (+0x20) src: server.dll:0x76e9ac
    int32_t m_nGrowFlags;             // +0x0c (+0x24) src: server.dll:0x76e9e0
    int32_t m_nUsedCount;             // +0x10 (+0x28) src: server.dll:0x76e9a1
    int32_t m_nHashAlign;             // +0x14 (+0x2c)
    int64_t m_nCompareState;          // +0x18 (+0x30)

    ~CSaveSectionHashTable() {
        if (m_nUsedCount != 0) {
            int32_t nRemaining = m_nUsedCount;
            int32_t nIdx = m_nBucketCount - 1;
            CSaveSectionHashSlot* pBuckets = m_pBuckets;
            while (nIdx >= 0) {
                if (pBuckets[nIdx].m_nKeyHash >= 0) {
                    pBuckets[nIdx].m_nKeyHash = static_cast<int32_t>(0x80000000u);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
                --nIdx;
            }
            m_nUsedCount = 0;
        }
        if ((m_nGrowFlags & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pBuckets) {
                g_pMemAlloc->Free(m_pBuckets);
                m_pBuckets = nullptr;
            }
            m_nBucketCount = 0;
        }
    }
};
static_assert(sizeof(CSaveSectionHashTable) == 0x20, "CSaveSectionHashTable size");

// 0xa8-byte block table entry owned by CSaveContextMap (server.dll:0x76c606 `mov edx, 0xa8`).
struct CSaveBlockTableEntry {
    CUtlVectorKV3<CSaveSectionEntry> m_vecSections; // +0x00..+0x18 src: server.dll:0x76ea09
    CSaveSectionHashTable m_SectionHash;            // +0x18..+0x38 src: server.dll:0x76e9a1
    CUtlStringSave m_sBlockName;                    // +0x38 src: server.dll:0x76e992
    int64_t m_nBlockVersion;                        // +0x40
    int64_t m_nDataOffset;                          // +0x48
    int64_t m_nDataSize;                            // +0x50
    int64_t m_nSectionCount;                        // +0x58
    int64_t m_nEntityCount;                         // +0x60
    int64_t m_nSymbolCount;                         // +0x68
    int64_t m_nBlockFlags;                          // +0x70
    int64_t m_nChecksum;                            // +0x78
    int64_t m_nWriteCursor;                         // +0x80
    int64_t m_nReadCursor;                          // +0x88
    void* m_pOwnerContext;                          // +0x90
    void* m_pBlockHandler;                          // +0x98
    int64_t m_nReservedTail;                        // +0xa0

    ~CSaveBlockTableEntry(); // server.dll:0x76e980, client.dll:0x721ca0 (5ch, 294 B x2)
};
static_assert(offsetof(CSaveBlockTableEntry, m_SectionHash) == 0x18, "CSaveBlockTableEntry::m_SectionHash");
static_assert(offsetof(CSaveBlockTableEntry, m_sBlockName) == 0x38, "CSaveBlockTableEntry::m_sBlockName");
static_assert(sizeof(CSaveBlockTableEntry) == 0xa8, "CSaveBlockTableEntry size");

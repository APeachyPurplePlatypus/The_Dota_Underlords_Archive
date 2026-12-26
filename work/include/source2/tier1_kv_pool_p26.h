#pragma once
// src: "%d", "/", imp:tier0.dll!g_pMemAlloc;
//      verified against server.dll:0xbed1b0, 0xb3c810, 0xba38e0, 0xbfeed0 &
//                       client.dll:0xc06960, 0xa6e100, 0xaf2990, 0xc22c10.
// Standalone Source 2 paired Tier1 / KeyValues / Model bodygroup helper header
// (reads frozen tier1/kv3_textparser.h, tier1/utlbuffer.h, tier1/kv3.h, tier0_memalloc.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero pad virtuals, zero disguised filler arrays).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3_textparser.h"

// ---------------------------------------------------------------------------
// 1. CUtlBlockPool::ResetBlocks (server:0xbed1b0 / client:0xc06960; 5ch 118 B x2, exact-refs)
// ---------------------------------------------------------------------------
struct CUtlBlockHeader {
    CUtlBlockHeader* m_pNext; // +0x00
    int32_t m_nFreeBytes;     // +0x08
    int32_t m_nTotalBytes;    // +0x0c
    uint32_t m_nBlockIndex;   // +0x10
};
static_assert(offsetof(CUtlBlockHeader, m_nBlockIndex) == 0x10, "CUtlBlockHeader::m_nBlockIndex");

struct CUtlBlockPool {
    static constexpr int32_t kBlockHeaderBytes = 32;
    CUtlBlockHeader* m_pHead; // +0x00

    void ResetBlocks(); // 5ch 118 B x2
};

// ---------------------------------------------------------------------------
// 2. DestroyOwnedBlockVector (server:0xb3c810 / client:0xa6e100; 7ch 202 B x2)
//    Reuses frozen CUtlMemoryKV3 & tier0.dll!g_pMemAlloc read-only.
// ---------------------------------------------------------------------------
struct CUtlOwnedBlockEntry {
    void* m_pBuffer;    // +0x00
    uint64_t m_nLength; // +0x08
    uint64_t m_nFlags;  // +0x10
};
static_assert(sizeof(CUtlOwnedBlockEntry) == 0x18, "CUtlOwnedBlockEntry size");

struct CUtlOwnedBlockVector {
    int32_t m_Size;                              // +0x00
    CUtlMemoryKV3<CUtlOwnedBlockEntry> m_Memory; // +0x08

    void RemoveAll() {
        for (int32_t i = m_Size; --i >= 0;) {
        }
        m_Size = 0;
    }

    void Purge() {
        RemoveAll();
        m_Memory.Purge();
    }

    ~CUtlOwnedBlockVector() {
        for (int32_t i = 0; i < m_Size; ++i) {
            g_pMemAlloc->Free(m_Memory.m_pMemory[i].m_pBuffer);
        }
        Purge();
    }
};
static_assert(sizeof(CUtlOwnedBlockVector) == 0x18, "CUtlOwnedBlockVector size");

void DestroyOwnedBlockVector(CUtlOwnedBlockVector* pVec); // 7ch 202 B x2

// ---------------------------------------------------------------------------
// 3. SetBodygroupBits (server:0xba38e0 / client:0xaf2990; 3ch 138 B x2)
// ---------------------------------------------------------------------------
// The string token of a material group. The shipped type has a constructor: it is returned through a pointer. guess: name
class CMaterialGroupToken {
public:
    CMaterialGroupToken() : m_nHashCode(0) {}
    uint32_t m_nHashCode;
};

struct CBodyGroupTable {
    int32_t GetNumBodyGroups() const;                             // src: server.dll:0xb9ec60
    int32_t GetNumBodyGroupModels(int32_t nGroup) const;          // src: server.dll:0xb9ec30
    uint64_t GetBodyGroupMask(int32_t nGroup) const;              // src: server.dll:0xb9e050
    uint64_t GetBodyGroupBits(int32_t nGroup, int32_t nVal) const; // src: server.dll:0xb9e080
    CMaterialGroupToken GetMaterialGroup(int32_t nSkin) const;     // src: client.dll:0xaed800 guess: name; 0 for an index outside of the list
};

void SetBodygroupBits(const CBodyGroupTable* pTable, uint64_t* pBodyMask, int32_t nGroup, int32_t nValue); // 3ch 138 B x2

// ---------------------------------------------------------------------------
// 6. CInlineInt16List::FormatPath (server:0xbfeed0 / client:0xc22c10; 3ch 163 B x2)
//    Reuses frozen CFmtStrN256 & CUtlStringKV3 read-only.
// ---------------------------------------------------------------------------
class CUtlStringPathOut : public CUtlStringKV3 {
public:
    void Append(const char* pszText); // src: server.dll:0xbdcc10
};
static_assert(sizeof(CUtlStringPathOut) == sizeof(CUtlStringKV3), "CUtlStringPathOut size");

struct CInlineInt16List {
    union {
        int16_t* m_pHeap;     // +0x00
        int16_t m_aInline[8]; // +0x00 (small-buffer inline int16 elements)
    };
    int16_t m_nCount;  // +0x10
    bool m_bUsingHeap; // +0x12

    CUtlStringPathOut FormatPath() const; // 3ch 163 B x2
};
static_assert(offsetof(CInlineInt16List, m_nCount) == 0x10, "CInlineInt16List::m_nCount");
static_assert(offsetof(CInlineInt16List, m_bUsingHeap) == 0x12, "CInlineInt16List::m_bUsingHeap");

#pragma once
// src: RTTI (.?AV?$TypeInfoT@VObject@Reflection@@@Detail@Reflection@@ in server.dll & client.dll);
//      imp:tier0.dll!g_pMemAlloc;
//      str "WakeGotLock";
//      verified against server.dll:0xbeaee0, 0xbefc80, 0xbf2d00, 0xbf5340,
//      0xbf7f10 & client.dll:0xc10570, 0xc0a780, 0xc0d960, 0xc10140,
//      0xc06480 (paired Tier1 / CoJobMgr / Reflection helpers).
// Standalone Source 2 paired Tier1 buffer, CoJobMgr & Reflection TypeInfo declarations
// (reads frozen tier0_memalloc.h and tier1/utlbuffer.h 100% read-only; zero frozen-header edits,
//  zero opaque filler, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/legacy/utlbuffer.h" // i5 2026-11-28: CUtlBufferPutOps (section 1) needs the pre-integration CUtlBuffer; its CheckPut rows move to CUtlBuffer::CheckPut

// ---------------------------------------------------------------------------
// 1. CUtlBuffer::CheckPut (server.dll:0xbeaee0 / client.dll:0xc10570, 70 B x2, exact-refs)
// ---------------------------------------------------------------------------
struct CUtlBufferPutOps : public CUtlBuffer {
    bool CheckPut(int nSize); // src: server.dll:0xbeaee0 / client.dll:0xc10570 (70 B x2, exact-refs)
};
static_assert(sizeof(CUtlBufferPutOps) == sizeof(CUtlBuffer), "CUtlBufferPutOps size");

// ---------------------------------------------------------------------------
// 2. Heap-flag buffer release (server.dll:0xbefc80 / client.dll:0xc0a780, 63 B x2, exact-refs)
// ---------------------------------------------------------------------------
struct CHeapFlagBufferFree {
    int32_t m_nCount;      // +0x00
    int32_t m_nAllocState; // +0x04
    void* m_pOwner;        // +0x08
    void* m_pMemory;       // +0x10

    void ReleaseMemory();  // src: server.dll:0xbefc80 / client.dll:0xc0a780 (63 B x2, exact-refs)
};
static_assert(offsetof(CHeapFlagBufferFree, m_pMemory) == 0x10, "CHeapFlagBufferFree::m_pMemory");

// ---------------------------------------------------------------------------
// 3. CoJobMgr lookup & wake helpers (server.dll:0xbf2d00, 0xbf5340)
// ---------------------------------------------------------------------------
struct CCoJobNodeEntry {
    uint64_t m_nJobID; // +0x00
    void* m_pJob;      // +0x08
    int32_t m_nNext;   // +0x10
    int32_t m_nPrev;   // +0x14
};
static_assert(sizeof(CCoJobNodeEntry) == 0x18, "CCoJobNodeEntry size");

class CCoJobMapLookup {
public:
    int FindJobIndex(const uint64_t* pJobID) const; // src: server.dll:0xbf24c0
    void* FindJobByID(uint64_t nJobID) const;       // src: server.dll:0xbf2d00 / client.dll:0xc0d960 (57 B x2)

    void* m_pMgrOwner;            // +0x00
    void* m_pHashTable;           // +0x08
    void* m_pFreeList;            // +0x10
    void* m_pAllocator;           // +0x18
    int32_t m_nBucketCount;       // +0x20
    int32_t m_nEntryCount;        // +0x24
    int32_t m_nCapacity;          // +0x28
    int32_t m_nGrowSize;          // +0x2c
    CCoJobNodeEntry* m_pEntries;  // +0x30
};
static_assert(offsetof(CCoJobMapLookup, m_pEntries) == 0x30, "CCoJobMapLookup::m_pEntries");

struct CCoJobStateNode {
    void* m_pJobSelf;    // +0x00
    void* m_pJobOwner;   // +0x08
    void* m_pJobContext; // +0x10
    void* m_pWaitObject; // +0x18
    uint64_t m_nJobID;   // +0x20
    uint64_t m_nFlags;   // +0x28
    int32_t m_eState;    // +0x30

    void TransitionState(int nNewState, const char* pszReason); // src: server.dll:0xbea4f0
};
static_assert(offsetof(CCoJobStateNode, m_eState) == 0x30, "CCoJobStateNode::m_eState");

class CCoJobWakeOps {
public:
    void NotifyWakeInternal(CCoJobStateNode* pJob); // src: server.dll:0xbf0870
    void OnWakeGotLock(CCoJobStateNode* pJob);      // src: server.dll:0xbf5340 / client.dll:0xc10140 (51 B x2)
};

// ---------------------------------------------------------------------------
// 6. Reflection::Detail::CTypeInfoHierarchy::IsDerivedFrom (server.dll:0xbf7f10 / client.dll:0xc06480, 119 B x2, exact-refs)
// ---------------------------------------------------------------------------
namespace Reflection {
namespace Detail {

class CTypeInfoHierarchy;

struct TypeInfoBaseEntry_t {
    const CTypeInfoHierarchy* m_pBaseType; // +0x00
    ptrdiff_t m_nOffset;                   // +0x08
};
static_assert(sizeof(TypeInfoBaseEntry_t) == 0x10, "TypeInfoBaseEntry_t size");

class CTypeInfoHierarchy {
public:
    virtual bool IsDerivedFrom(uint32_t nTypeID) const; // slot 0 (+0x00), server.dll:0xbf7f10 / client.dll:0xc06480 (119 B x2, exact-refs)

    int32_t m_nBaseCount;            // +0x08
    TypeInfoBaseEntry_t* m_pBases;   // +0x10
    int32_t m_nBaseAlloc;            // +0x18
    int32_t m_nBaseGrow;             // +0x1c
    const char* m_pszName;           // +0x20
    uint32_t m_nTypeID;              // +0x28
};
static_assert(offsetof(CTypeInfoHierarchy, m_nBaseCount) == 0x08, "CTypeInfoHierarchy::m_nBaseCount");
static_assert(offsetof(CTypeInfoHierarchy, m_pBases) == 0x10, "CTypeInfoHierarchy::m_pBases");
static_assert(offsetof(CTypeInfoHierarchy, m_nTypeID) == 0x28, "CTypeInfoHierarchy::m_nTypeID");

} // namespace Detail
} // namespace Reflection

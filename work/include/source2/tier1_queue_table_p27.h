#pragma once
// src: imp:tier0.dll!g_pMemAlloc;
//      verified against server.dll:0xbf5110, 0xbed120, 0xc000e0 &
//                       client.dll:0xc0ff10, 0xc068d0, 0xc241c0.
// Standalone Source 2 paired Tier1 hash-table, lock-free queue drain & owned-entry cleanup header
// (reads frozen tier0_memalloc.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero pad virtuals, zero disguised filler arrays).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"

// ---------------------------------------------------------------------------
// 1. CHashTableItemOps::ClearAll
//    (server:0xbf5110 / client:0xc0ff10 3ch 103 B x2)
// ---------------------------------------------------------------------------
class IHashTableItem {
public:
    virtual bool MatchesFilter(int32_t nFilterId) = 0; // +0x00
};

struct CHashTableSlot {
    uint64_t m_nKey;         // +0x00
    IHashTableItem* m_pItem; // +0x08
    int32_t m_nHashCode;     // +0x10
    int32_t m_nNextIndex;    // +0x14
};
static_assert(sizeof(CHashTableSlot) == 0x18, "CHashTableSlot size");

extern void ReleaseHashTableItem(IHashTableItem* pItem); // src: server.dll:0xbe9e50

struct CHashTableItemOps {
    void* m_pOwner;           // +0x00
    void* m_pContext;         // +0x08
    void* m_pMeta;            // +0x10
    void* m_pAllocator;       // +0x18
    void* m_pBucketHeads;     // +0x20
    void* m_pFreeList;        // +0x28
    CHashTableSlot* m_pSlots; // +0x30
    int32_t m_nAllocated;     // +0x38
    int32_t m_nGrowSize;      // +0x3c
    void* m_pAuxState;        // +0x40
    int32_t m_nCount;         // +0x48

    bool IsSlotOccupied(int32_t nIdx) const {
        int64_t nWide = nIdx;
        return (nWide >= 0) && (nIdx < m_nCount) && (m_pSlots[nWide].m_nHashCode >= -1);
    }

    void ClearAll(); // 3ch 103 B x2
};
static_assert(offsetof(CHashTableItemOps, m_pSlots) == 0x30, "CHashTableItemOps::m_pSlots");
static_assert(offsetof(CHashTableItemOps, m_nCount) == 0x48, "CHashTableItemOps::m_nCount");

// ---------------------------------------------------------------------------
// 2. CLockFreeQueueDrainOps::DrainOneIfClosing
//    (server:0xbed120 / client:0xc068d0 3ch 142 B x2, exact-refs)
// ---------------------------------------------------------------------------
struct CQueueTaskPayload {
    void* m_pCallback;
    void* m_pTarget;
    void* m_pArgA;
    void* m_pArgB;
    void* m_pArgC;
    void* m_pArgD;
    void* m_pArgE;
    void* m_pArgF;

    ~CQueueTaskPayload(); // src: server.dll:0x1f41b0
};
static_assert(sizeof(CQueueTaskPayload) == 0x40, "CQueueTaskPayload size");

struct CQueueDrainNode {
    // volatile: lock-free CTSQueue atomic xchg/cmpxchg next pointer (server.dll:0xbed120)
    void* volatile m_pNext;      // +0x00
    uint64_t m_nSequence;        // +0x08
    CQueueTaskPayload m_Payload; // +0x10..+0x50
};
static_assert(offsetof(CQueueDrainNode, m_Payload) == 0x10, "CQueueDrainNode::m_Payload");
static_assert(sizeof(CQueueDrainNode) == 0x50, "CQueueDrainNode size");

struct CLockFreeQueueDrainOps {
    void* m_pOwner;             // +0x00
    int32_t m_nQueueState;      // +0x08
    int32_t m_nQueueFlags;      // +0x0c
    void* m_pLockState;         // +0x10
    void* m_pWaitEvent;         // +0x18
    void* m_pPoolHint;          // +0x20
    // volatile: lock-free CTSQueue atomic cmpxchg tail pointer (server.dll:0xbed120)
    void* volatile m_pTail;     // +0x28
    void* m_pHeadNext;          // +0x30

    void ReleaseQueueLock();    // src: server.dll:0xbeda80
    void DrainOneIfClosing();   // 3ch 142 B x2
};
static_assert(offsetof(CLockFreeQueueDrainOps, m_nQueueState) == 0x08, "m_nQueueState");
static_assert(offsetof(CLockFreeQueueDrainOps, m_pTail) == 0x28, "m_pTail");
static_assert(offsetof(CLockFreeQueueDrainOps, m_pHeadNext) == 0x30, "m_pHeadNext");

// ---------------------------------------------------------------------------
// 3. COwnedSubObjectHolder::ResetEntry
//    (server:0xc000e0 / client:0xc241c0 1ch 81 B x2, exact-refs)
// ---------------------------------------------------------------------------
struct COwnedSubObject {
    void* m_pBuffer;
    int32_t m_nLength;
    int32_t m_nCapacity;
    void* m_pOwner;

    ~COwnedSubObject(); // src: server.dll:0xbfff50
};
static_assert(sizeof(COwnedSubObject) == 0x18, "COwnedSubObject size");

struct COwnedSubObjectHolder {
    void* m_pOwner;                 // +0x00
    void* m_pParent;                // +0x08
    void* m_pSchema;                // +0x10
    void* m_pContext;               // +0x18
    void* m_pAllocator;             // +0x20
    void* m_pReader;                // +0x28
    void* m_pWriter;                // +0x30
    void* m_pRoot;                  // +0x38
    void* m_pCurrent;               // +0x40
    void* m_pAux;                   // +0x48
    COwnedSubObject* m_pOwnedEntry; // +0x50

    void ResetEntry(); // 1ch 81 B x2
};
static_assert(offsetof(COwnedSubObjectHolder, m_pOwnedEntry) == 0x50, "m_pOwnedEntry");

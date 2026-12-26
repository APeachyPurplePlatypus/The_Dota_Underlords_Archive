// src: guess - Refcounted resource entry move-to-destination helper (r21 wave1 2-DLL twin)
//   server.dll:0xba4400 / client.dll:0xaf3f50 (230 B x 2 = 460 B)
// Canonical recipe: game (14.29.30148, valve profile, flags: /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

struct RefCountedPayload {
    uint64_t m_owner;
    uint64_t m_meta;
    uint8_t m_nFlags; // +0x10
    uint8_t m_flagsExt[7];
    // volatile: atomic refcount mutated via _InterlockedIncrement/_InterlockedDecrement
    volatile long m_nRefCount; // +0x18
};

struct RefHandleMgr {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void OnZeroRefs(RefCountedPayload* pPayload) = 0;                                  // +0x10
    virtual void OnAddRef(RefCountedPayload* pPayload, int nKind, RefCountedPayload** pp) = 0; // +0x18
    virtual void OnRelease(RefCountedPayload* pPayload, int nKind, RefCountedPayload** pp) = 0;// +0x20
};

extern RefHandleMgr* g_pRefHandleMgr;

struct ResourceVec2 {
    float x;
    float y;
};

struct ResourceHandleEntry {
    RefCountedPayload* m_pPayload; // +0x00
    uint64_t m_nField08;           // +0x08
    uint64_t m_nField10;           // +0x10
    uint8_t m_bFlag18;             // +0x18
    uint8_t m_bFlag19;             // +0x19
    uint16_t m_nReserved1a;        // +0x1a
    ResourceVec2 m_vec1c;          // +0x1c
    uint32_t m_nField24;           // +0x24

    void MoveTo(ResourceHandleEntry* pDst);
};
static_assert(offsetof(ResourceHandleEntry, m_vec1c) == 0x1c, "m_vec1c");
static_assert(offsetof(ResourceHandleEntry, m_nField24) == 0x24, "m_nField24");

static inline void ReleaseRef(RefCountedPayload** ppSlot)
{
    if (*ppSlot && g_pRefHandleMgr) {
        if ((*ppSlot)->m_nFlags & 0x20) {
            g_pRefHandleMgr->OnRelease(*ppSlot, 2, ppSlot);
        }
        _InterlockedDecrement(&(*ppSlot)->m_nRefCount);
        if (g_pRefHandleMgr && (*ppSlot)->m_nRefCount == 0) {
            g_pRefHandleMgr->OnZeroRefs(*ppSlot);
        }
        *ppSlot = nullptr;
    }
}

static inline void AssignRef(RefCountedPayload** ppSlot, RefCountedPayload* pNew)
{
    *ppSlot = pNew;
    if (pNew) {
        if (pNew->m_nFlags & 0x20) {
            g_pRefHandleMgr->OnAddRef(pNew, 2, ppSlot);
        }
        _InterlockedIncrement(&(*ppSlot)->m_nRefCount);
    }
}

void ResourceHandleEntry::MoveTo(ResourceHandleEntry* pDst)
{
    ReleaseRef(&pDst->m_pPayload);
    AssignRef(&pDst->m_pPayload, m_pPayload);
    pDst->m_nField08 = m_nField08;
    pDst->m_nField10 = m_nField10;
    pDst->m_bFlag18 = m_bFlag18;
    pDst->m_bFlag19 = m_bFlag18;
    pDst->m_vec1c = m_vec1c;
    pDst->m_nField24 = m_nField24;
    m_nField08 = 0;
    m_nField10 = 0;
    m_bFlag18 = 0;
}

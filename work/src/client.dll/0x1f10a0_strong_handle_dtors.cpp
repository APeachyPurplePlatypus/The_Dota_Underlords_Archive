// src: RTTI (.?AVIToolObject@@ vtable client.dll:0xd08d80) + guess for derived member layout
// Targets:
//   client.dll:0x1f12c0 (214 B) - StrongHandlePair dtor (+0x08, +0x00)
//   client.dll:0x1f1180 (319 B) - StrongHandleTriplet dtor (+0x48, +0x30, +0x18)
//   client.dll:0x1f10a0 (222 B) - StrongHandleOffsetPair dtor (+0x98, +0x90)
//   client.dll:0x1f0dc0 (723 B) - ToolObjectResourceDtor dtor

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

struct ResourceBinding_t {
    void* m_pData;          // +0x00
    uint64_t m_nName;       // +0x08
    uint32_t m_nFlags;      // +0x10
    uint32_t m_nReserved14; // +0x14
    // volatile: atomic refcount decremented by lock dec dword ptr [rdx+0x18]
    volatile long m_nRefs;  // +0x18 (src: lock dec dword ptr [rdx+0x18])
};

struct IResourceHandleUtils {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void DestroyResource(const ResourceBinding_t* pBinding) = 0; // +0x10
    virtual void Slot3() = 0;
    virtual void OnReleaseHandle(const ResourceBinding_t* pBinding, int nMode, const ResourceBinding_t** ppBinding) = 0; // +0x20
};

extern IResourceHandleUtils* g_pResourceHandleUtils; // src: client.dll:0x111bc68

struct StrongResourceHandle_t {
    const ResourceBinding_t* m_pBinding; // +0x00

    ~StrongResourceHandle_t() {
        const ResourceBinding_t* pBinding = m_pBinding;
        if (pBinding && g_pResourceHandleUtils) {
            if (pBinding->m_nFlags & 0x20u) {
                g_pResourceHandleUtils->OnReleaseHandle(pBinding, 2, &m_pBinding);
                pBinding = m_pBinding;
            }
            _InterlockedDecrement(&const_cast<ResourceBinding_t*>(pBinding)->m_nRefs);
            if (g_pResourceHandleUtils && m_pBinding->m_nRefs == 0) {
                g_pResourceHandleUtils->DestroyResource(m_pBinding);
            }
            m_pBinding = nullptr;
        }
    }
};
static_assert(sizeof(StrongResourceHandle_t) == 0x08, "StrongResourceHandle_t");

template <class T>
struct ToolUtlMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~ToolUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <class T>
struct ToolUtlVector {
    int m_Size;                 // +0x00
    ToolUtlMemory<T> m_Memory;  // +0x08

    ~ToolUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(ToolUtlVector<void*>) == 0x18, "ToolUtlVector");

struct OpaqueBlock64 {
    uint64_t a, b, c, d, e, f, g, h;
};
struct OpaqueBlock16 {
    uint64_t a, b;
};

// src: guess - pair of material strong handles (+0x00, +0x08), dtor at client.dll:0x1f12c0
struct StrongHandlePair {
    StrongResourceHandle_t m_hFirst;  // +0x00
    StrongResourceHandle_t m_hSecond; // +0x08
    uint64_t m_nMeta0;                // +0x10
    uint64_t m_nMeta1;                // +0x18
    ~StrongHandlePair();
};
static_assert(offsetof(StrongHandlePair, m_hFirst) == 0x00, "m_hFirst");
static_assert(offsetof(StrongHandlePair, m_hSecond) == 0x08, "m_hSecond");
static_assert(sizeof(StrongHandlePair) == 0x20, "StrongHandlePair");

StrongHandlePair::~StrongHandlePair() {}

// src: guess - block holding three material strong handles (+0x18, +0x30, +0x48), dtor at client.dll:0x1f1180
struct StrongHandleTriplet {
    uint64_t m_nHead0;                // +0x00
    uint64_t m_nHead1;                // +0x08
    uint64_t m_nHead2;                // +0x10
    StrongResourceHandle_t m_hFirst;  // +0x18
    OpaqueBlock16 m_Meta1;            // +0x20
    StrongResourceHandle_t m_hSecond; // +0x30
    OpaqueBlock16 m_Meta2;            // +0x38
    StrongResourceHandle_t m_hThird;  // +0x48
    OpaqueBlock16 m_Meta3;            // +0x50
    OpaqueBlock16 m_Tail0;            // +0x60
    OpaqueBlock16 m_Tail1;            // +0x70
    ~StrongHandleTriplet();
};
static_assert(offsetof(StrongHandleTriplet, m_hFirst) == 0x18, "m_hFirst");
static_assert(offsetof(StrongHandleTriplet, m_hSecond) == 0x30, "m_hSecond");
static_assert(offsetof(StrongHandleTriplet, m_hThird) == 0x48, "m_hThird");
static_assert(sizeof(StrongHandleTriplet) == 0x80, "StrongHandleTriplet");

StrongHandleTriplet::~StrongHandleTriplet() {}

// src: guess - block holding two material strong handles (+0x90, +0x98), dtor at client.dll:0x1f10a0
struct StrongHandleOffsetPair {
    OpaqueBlock64 m_Blk0;             // +0x00
    OpaqueBlock64 m_Blk1;             // +0x40
    OpaqueBlock16 m_Blk2;             // +0x80
    StrongResourceHandle_t m_hFirst;  // +0x90
    StrongResourceHandle_t m_hSecond; // +0x98
    ~StrongHandleOffsetPair();
};
static_assert(offsetof(StrongHandleOffsetPair, m_hFirst) == 0x90, "m_hFirst");
static_assert(offsetof(StrongHandleOffsetPair, m_hSecond) == 0x98, "m_hSecond");

StrongHandleOffsetPair::~StrongHandleOffsetPair() {}


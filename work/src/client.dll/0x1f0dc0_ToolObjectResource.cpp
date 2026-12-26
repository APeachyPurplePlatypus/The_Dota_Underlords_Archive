// src: RTTI (.?AVIToolObject@@ vtable client.dll:0xd08d80) + guess for derived member layout
// Target: client.dll:0x1f0dc0 (723 B) - ToolObjectResource::~ToolObjectResource()
// Uses canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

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

// Out-of-line member destructors defined in client.dll:0x1f12c0 / 0x1f1180 / 0x1f10a0
struct StrongHandlePair {
    StrongResourceHandle_t m_hFirst;  // +0x00
    StrongResourceHandle_t m_hSecond; // +0x08
    uint64_t m_nMeta0;                // +0x10
    uint64_t m_nMeta1;                // +0x18
    ~StrongHandlePair();
};
static_assert(sizeof(StrongHandlePair) == 0x20, "StrongHandlePair");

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
static_assert(sizeof(StrongHandleTriplet) == 0x80, "StrongHandleTriplet");

struct StrongHandleOffsetPair {
    OpaqueBlock64 m_Blk0;             // +0x00
    OpaqueBlock64 m_Blk1;             // +0x40
    OpaqueBlock16 m_Blk2;             // +0x80
    StrongResourceHandle_t m_hFirst;  // +0x90
    StrongResourceHandle_t m_hSecond; // +0x98
    ~StrongHandleOffsetPair();
};
static_assert(sizeof(StrongHandleOffsetPair) == 0xa0, "StrongHandleOffsetPair");

// src: client.dll:0xaf4d00 (non-.pdata thunk calling g_pMemAlloc->Free(m_pPtr))
extern "C" void FreeOwnedBlock(void** ppBlock);

struct OwnedBlockPtr {
    void* m_pBlock;
    ~OwnedBlockPtr() {
        if (m_pBlock) {
            FreeOwnedBlock(&m_pBlock);
        }
    }
};

// src: RTTI (.?AVIToolObject@@, vtable client.dll:0xd08d80)
class IToolObject {
public:
    virtual ~IToolObject() {}
};

// src: guess - derived IToolObject holding resource handles and UtlVectors, dtor at client.dll:0x1f0dc0
class __declspec(novtable) ToolObjectResource : public IToolObject {
public:
    ~ToolObjectResource() override;

    OpaqueBlock64 m_Base008[5];          // +0x008..+0x148
    uint64_t m_nBase148;                 // +0x148
    uint64_t m_nBase150;                 // +0x150
    uint64_t m_nBase158;                 // +0x158
    StrongHandleOffsetPair m_OffsetPair; // +0x160..+0x200
    OpaqueBlock64 m_Mid200[6];           // +0x200..+0x380
    uint64_t m_nMid380[6];               // +0x380..+0x3b0
    OwnedBlockPtr m_Owned3B0;            // +0x3b0
    OpaqueBlock64 m_Mid3B8;              // +0x3b8..+0x3f8
    uint64_t m_nMid3F8[3];               // +0x3f8..+0x410
    StrongResourceHandle_t m_hMat410;    // +0x410
    uint64_t m_nMid418[3];               // +0x418..+0x430
    StrongHandleTriplet m_Triplet430;    // +0x430..+0x4b0
    StrongHandlePair m_Pair4B0;          // +0x4b0..+0x4d0
    StrongResourceHandle_t m_hMat4D0;    // +0x4d0
    StrongResourceHandle_t m_hMat4D8;    // +0x4d8
    uint64_t m_nMid4E0[5];               // +0x4e0..+0x508
    ToolUtlVector<void*> m_Vec508;       // +0x508
    ToolUtlVector<void*> m_Vec520;       // +0x520
    ToolUtlVector<void*> m_Vec538;       // +0x538
};
static_assert(offsetof(ToolObjectResource, m_OffsetPair) == 0x160, "m_OffsetPair");
static_assert(offsetof(ToolObjectResource, m_Owned3B0) == 0x3b0, "m_Owned3B0");
static_assert(offsetof(ToolObjectResource, m_hMat410) == 0x410, "m_hMat410");
static_assert(offsetof(ToolObjectResource, m_Triplet430) == 0x430, "m_Triplet430");
static_assert(offsetof(ToolObjectResource, m_Pair4B0) == 0x4b0, "m_Pair4B0");
static_assert(offsetof(ToolObjectResource, m_hMat4D0) == 0x4d0, "m_hMat4D0");
static_assert(offsetof(ToolObjectResource, m_hMat4D8) == 0x4d8, "m_hMat4D8");
static_assert(offsetof(ToolObjectResource, m_Vec508) == 0x508, "m_Vec508");
static_assert(offsetof(ToolObjectResource, m_Vec520) == 0x520, "m_Vec520");
static_assert(offsetof(ToolObjectResource, m_Vec538) == 0x538, "m_Vec538");

ToolObjectResource::~ToolObjectResource() {}

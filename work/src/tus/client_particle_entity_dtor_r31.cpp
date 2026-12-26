// src: guess - class destructor releasing two CStrongHandles (0x111bc68), one intrusive ref node, and seven double-purge CUtlVectors
// client.dll:0x740f10 (1,107 B, build 552) - guess: CParticlePropEntityDtor::~CParticlePropEntityDtor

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

struct ParticleRefNode_t;
struct ParticleRefTarget_t {
    uint64_t m_nHeader;
    ParticleRefNode_t* m_pHead; // +0x08
};

struct ParticleRefNode_t {
    ParticleRefNode_t* m_pNext;   // +0x00
    ParticleRefNode_t* m_pPrev;   // +0x08
    ParticleRefTarget_t* m_pTarget; // +0x10

    ~ParticleRefNode_t() {
        if (m_pTarget) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pTarget->m_pHead == this) {
                ParticleRefNode_t* pNext = m_pNext;
                m_pTarget->m_pHead = pNext;
                if (pNext) {
                    pNext->m_pPrev = nullptr;
                }
            }
            m_pPrev = nullptr;
            m_pNext = nullptr;
            m_pTarget = nullptr;
        }
    }
};
static_assert(sizeof(ParticleRefNode_t) == 0x18, "ParticleRefNode_t");

template <class T>
struct ParticleUtlMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~ParticleUtlMemory() { Purge(); }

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
struct ParticleUtlVector {
    int m_Size;                    // +0x00
    ParticleUtlMemory<T> m_Memory; // +0x08

    ~ParticleUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(ParticleUtlVector<void*>) == 0x18, "ParticleUtlVector");

struct ParticleBaseChunk64 {
    uint64_t a, b, c, d, e, f, g, h;
};
struct ParticleBaseChunk512 {
    ParticleBaseChunk64 c0, c1, c2, c3, c4, c5, c6, c7;
};
static_assert(sizeof(ParticleBaseChunk512) == 0x200, "ParticleBaseChunk512");

class CParticlePropEntityBase {
public:
    ~CParticlePropEntityBase(); // src: client.dll:0x7c4ba0

    ParticleBaseChunk512 m_Lo000; // +0x000..+0x1ff
    ParticleBaseChunk512 m_Hi200; // +0x200..+0x3ff
    ParticleBaseChunk64 m_Tail400; // +0x400..+0x43f
    ParticleBaseChunk64 m_Tail440; // +0x440..+0x47f
    ParticleBaseChunk64 m_Tail480; // +0x480..+0x4bf
    uint64_t m_nTail4C0, m_nTail4C8, m_nTail4D0, m_nTail4D8, m_nTail4E0;
};
static_assert(sizeof(CParticlePropEntityBase) == 0x4e8, "CParticlePropEntityBase");

class CParticlePropEntityDtor : public CParticlePropEntityBase {
public:
    ~CParticlePropEntityDtor();

    ParticleUtlVector<void*> m_Vec4E8;  // +0x4e8
    uint64_t m_nGap500;                 // +0x500
    uint64_t m_nGap508;                 // +0x508
    uint64_t m_nGap510;                 // +0x510
    StrongResourceHandle_t m_Handle518; // +0x518
    ParticleUtlVector<void*> m_Vec520;  // +0x520
    ParticleUtlVector<void*> m_Vec538;  // +0x538
    ParticleUtlVector<void*> m_Vec550;  // +0x550
    ParticleUtlVector<void*> m_Vec568;  // +0x568
    ParticleUtlVector<void*> m_Vec580;  // +0x580
    ParticleUtlVector<void*> m_Vec598;  // +0x598
    uint64_t m_nGap5B0;                 // +0x5b0
    ParticleRefNode_t m_Ref5B8;         // +0x5b8
    uint64_t m_nGap5D0;                 // +0x5d0
    StrongResourceHandle_t m_Handle5D8; // +0x5d8
};
static_assert(offsetof(CParticlePropEntityDtor, m_Vec4E8) == 0x4e8, "m_Vec4E8");
static_assert(offsetof(CParticlePropEntityDtor, m_Handle518) == 0x518, "m_Handle518");
static_assert(offsetof(CParticlePropEntityDtor, m_Vec520) == 0x520, "m_Vec520");
static_assert(offsetof(CParticlePropEntityDtor, m_Vec598) == 0x598, "m_Vec598");
static_assert(offsetof(CParticlePropEntityDtor, m_Ref5B8) == 0x5b8, "m_Ref5B8");
static_assert(offsetof(CParticlePropEntityDtor, m_Handle5D8) == 0x5d8, "m_Handle5D8");

CParticlePropEntityDtor::~CParticlePropEntityDtor() {
}

#pragma once
// src: server.dll:0x3f3870, client.dll:0x2b4560 (RTTI .?AVCLightQueryGameSystem@@, vtable server.dll:0xe36a68)
// Source 2 CLightQueryGameSystem layout and destructor declaration.

#include <stddef.h>
#include <stdint.h>
#include "entity_common.h"

template <typename T>
struct CLightQueryUtlMemory {
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000u,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000u,
        GROW_MASK = 0x3FFFFFFFu,
        EXTERNAL_FLAGS = 0xC0000000u
    };

    T* m_pMemory;
    int m_nAllocationCount;
    uint32_t m_nGrowSize;

    ~CLightQueryUtlMemory() { Purge(); }

    void SetExternalBuffer(T* pMemory, int numElements) {
        m_pMemory = pMemory;
        m_nAllocationCount = numElements;
        m_nGrowSize = EXTERNAL_BUFFER_MARKER;
    }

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

template <typename T>
struct CLightQueryUtlVector {
    int m_Size;
    CLightQueryUtlMemory<T> m_Memory;

    ~CLightQueryUtlVector() { Purge(); }

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

template <typename T, int N>
struct CLightQueryUtlMemoryFixedGrowable : public CLightQueryUtlMemory<T> {
    T m_pFixedMemory[N];

    void Purge() {
        T* pFixed = m_pFixedMemory;
        if (this->m_nAllocationCount >= 0 && this->m_pMemory != pFixed) {
            if (this->m_pMemory && (this->m_nGrowSize & CLightQueryUtlMemory<T>::EXTERNAL_FLAGS) == 0) {
                g_pMemAlloc->Free(this->m_pMemory);
            }
            uint32_t nGrow = this->m_nGrowSize & CLightQueryUtlMemory<T>::GROW_MASK;
            this->SetExternalBuffer(pFixed, N);
            this->m_nGrowSize = nGrow | CLightQueryUtlMemory<T>::EXTERNAL_CONST_BUFFER_MARKER;
        }
    }
};

template <typename T, int N>
struct CLightQueryUtlVectorFixedGrowable {
    int m_Size;
    CLightQueryUtlMemoryFixedGrowable<T, N> m_Memory;

    ~CLightQueryUtlVectorFixedGrowable() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

struct CLightQueryBitVec {
    uint32_t m_numBits;
    uint32_t m_numInts;
    uint32_t* m_pInts;
    uint64_t m_inlineStorage;

    ~CLightQueryBitVec() {
        if (m_numInts > 1) {
            g_pMemAlloc->Free(m_pInts);
        }
        m_pInts = nullptr;
    }
};
static_assert(sizeof(CLightQueryBitVec) == 0x18, "CLightQueryBitVec size");

struct LightQuerySample_t { int32_t m_nHandle; };
struct LightQueryEntity_t { int32_t m_nIndex; };
struct LightQueryBucket_t { int32_t m_nBucket; };
struct LightQueryPending_t { int32_t m_nPending; };
struct LightQueryWorkItem_t { int32_t m_nKey; };
struct LightQueryResult_t { int32_t m_nResult; };
struct LightQueryActiveSlot_t { uint32_t m_nSlot; };

struct LightQueryBoundsState_t {
    int32_t m_nActiveQueryCount;
    int32_t m_nGeneration;
    float m_flMinBounds[3];
    float m_flMaxBounds[3];
    uint64_t m_nFrameStamp;
    void* m_pWorldContext;
};
static_assert(sizeof(LightQueryBoundsState_t) == 0x30, "LightQueryBoundsState_t size");

class CLightQueryGameSystem : public CBaseGameSystem {
public:
    CLightQueryUtlVector<LightQuerySample_t> m_vecSamples;               // +0x18
    CLightQueryUtlVector<LightQueryEntity_t> m_vecEntities;              // +0x30
    CLightQueryBitVec m_DirtyBits;                                       // +0x48
    CLightQueryUtlVector<LightQueryBucket_t> m_vecBuckets;               // +0x60
    LightQueryBoundsState_t m_BoundsState;                               // +0x78
    CLightQueryUtlVector<LightQueryPending_t> m_vecPending;              // +0xa8
    CLightQueryUtlVector<LightQueryWorkItem_t> m_vecWorkItems;           // +0xc0
    CLightQueryUtlVector<LightQueryResult_t> m_vecResults;               // +0xd8
    CLightQueryUtlVectorFixedGrowable<LightQueryActiveSlot_t, 4> m_vecActiveSlots; // +0xf0
    uint64_t m_nSystemFlags;                                             // +0x118

    ~CLightQueryGameSystem() override;
};

static_assert(offsetof(CLightQueryGameSystem, m_vecSamples) == 0x18, "m_vecSamples offset");
static_assert(offsetof(CLightQueryGameSystem, m_DirtyBits) == 0x48, "m_DirtyBits offset");
static_assert(offsetof(CLightQueryGameSystem, m_vecPending) == 0xa8, "m_vecPending offset");
static_assert(offsetof(CLightQueryGameSystem, m_vecActiveSlots) == 0xf0, "m_vecActiveSlots offset");
static_assert(sizeof(CLightQueryGameSystem) == 0x120, "CLightQueryGameSystem size");

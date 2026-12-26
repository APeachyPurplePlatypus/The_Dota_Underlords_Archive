// src: RTTI (.?AV?$CInterpolatedVarArrayBase@VVector@@$0A@$0A@V?$CGlobalInterpolationLerpFuncs@VVector@@@@@@,
//            .?AV?$CInterpolatedVarArrayBase@M$0A@$00V?$CGlobalInterpolationLerpFuncs@M@@@@,
//            .?AV?$CInterpolatedVarArrayBase@UEnableRenderingInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UEnableRenderingInfo_t@@@@@@,
//            .?AV?$CInterpolatedVarArrayBase@UMeshGroupMaskInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UMeshGroupMaskInfo_t@@@@@@);
//      public Source SDK interpolatedvar.h / CHistoryRingBuffer<T>::EnsureCapacity;
//      disasm client.dll:0x30ada0 (466 B), 0x60e1e0 (439 B), 0x2586c0 (432 B), 0x79d850 (433 B),
//             server.dll:0x0b2e40 (432 B), 0x7abf40 (433 B).

#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_interpolated_var_owner_lerp.h"

struct Vector3f {
    float x, y, z;
    Vector3f& operator=(const Vector3f& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};
static_assert(sizeof(Vector3f) == 12, "Vector3f size");

struct EnableRenderingInfo_t {
    uint32_t m_nFlags;
};
static_assert(sizeof(EnableRenderingInfo_t) == 4, "EnableRenderingInfo_t size");

struct MeshGroupMaskInfo_t {
    uint64_t m_nMask;
};
static_assert(sizeof(MeshGroupMaskInfo_t) == 8, "MeshGroupMaskInfo_t size");

struct SampleHeader_t {
    int32_t m_nTick;
    int16_t m_nSlot;
};
static_assert(sizeof(SampleHeader_t) == 8, "SampleHeader_t size");

inline void* MemAlloc_AllocAligned16(size_t nSize) {
    if (nSize == 0) {
        return nullptr;
    }
    uintptr_t pRaw = reinterpret_cast<uintptr_t>(g_pMemAlloc->RegionAlloc(0x36, nSize + 16 + sizeof(void*) - 1));
    uintptr_t pAligned = (pRaw + 16 + sizeof(void*) - 1) & ~static_cast<uintptr_t>(16 - 1);
    reinterpret_cast<uintptr_t*>(pAligned)[-1] = pRaw;
    return reinterpret_cast<void*>(pAligned);
}

inline void MemAlloc_FreeAligned(void* pMem) {
    if (pMem) {
        void** pAligned = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(pMem) & ~static_cast<uintptr_t>(7));
        g_pMemAlloc->RegionFree(0x37, pAligned[-1]);
    }
}

template <typename T>
struct CHistoryRingBuffer {
    void* m_pData;
    uint32_t m_nHeadIdx : 6;
    uint32_t m_nElemCount : 6;
    uint32_t m_bTrivialCopy : 1;
    uint32_t m_nCount : 6;
    uint32_t m_nCapacity : 6;
    uint32_t m_nGrowSize : 6;
    uint32_t m_nReserved : 1;
    uint32_t m_nFreeSlotMask;
    int32_t m_nMeta0;
    int32_t m_nGapTicks;
    uint64_t m_nMeta2;

    int WrapIndex(int nIdx) const {
        int nCap = static_cast<int>(m_nCapacity);
        if (nIdx >= nCap) {
            nIdx -= nCap;
        }
        return nIdx;
    }

    SampleHeader_t* Headers() const {
        return static_cast<SampleHeader_t*>(m_pData);
    }

    T* ValuesBase() const {
        return reinterpret_cast<T*>(Headers() + m_nCapacity);
    }

    void EnsureCapacity(int nMinCapacity); // src: client.dll:0x30ada0
};
static_assert(sizeof(CHistoryRingBuffer<Vector3f>) == 0x20, "CHistoryRingBuffer size");

template <typename T>
void CHistoryRingBuffer<T>::EnsureCapacity(int nMinCapacity) {
    if (nMinCapacity <= static_cast<int>(m_nCapacity) || m_nCapacity >= 32) {
        return;
    }
    uint32_t nGrow = m_nGrowSize;
    int nNewCap = static_cast<int>(((static_cast<uint32_t>(nMinCapacity) + nGrow - 1) / nGrow) * nGrow);
    if (nNewCap > 32) {
        nNewCap = 32;
    }
    size_t nAllocSize = static_cast<size_t>(nNewCap) * (sizeof(SampleHeader_t) + static_cast<size_t>(m_nElemCount) * sizeof(T));
    void* pNewData = MemAlloc_AllocAligned16(nAllocSize);
    size_t nHeaderBytes = static_cast<size_t>(nNewCap) * sizeof(SampleHeader_t);
    memset(pNewData, 0, nHeaderBytes);
    SampleHeader_t* pNewHeaders = static_cast<SampleHeader_t*>(pNewData);
    T* pNewValues = reinterpret_cast<T*>(pNewHeaders + nNewCap);
    uint32_t nNewTotal = static_cast<uint32_t>(nNewCap) * m_nElemCount;
    for (int i = 0; i < static_cast<int>(nNewTotal); ++i) {
        new (&pNewValues[i]) T;
    }

    if (m_pData != nullptr) {
        for (uint32_t i = 0; static_cast<int>(i) < static_cast<int>(m_nCount); ++i) {
            int nRingIdx = WrapIndex(static_cast<int>(m_nHeadIdx) + static_cast<int>(i));
            pNewHeaders[static_cast<int>(i)] = Headers()[nRingIdx];
        }
        m_nHeadIdx = 0;
        uint32_t nTotalElems = m_nCapacity * m_nElemCount;
        T* pSrc = ValuesBase();
        for (uint32_t i = 0; i != nTotalElems; ++i) {
            if (m_bTrivialCopy) {
                memcpy(pNewValues, pSrc, sizeof(T));
            } else {
                *pNewValues = *pSrc;
            }
            pSrc->~T();
            ++pNewValues;
            ++pSrc;
        }
    }

    m_nCapacity = nNewCap;
    MemAlloc_FreeAligned(m_pData);
    m_pData = pNewData;
}

template void CHistoryRingBuffer<Vector3f>::EnsureCapacity(int);
template void CHistoryRingBuffer<float>::EnsureCapacity(int);
template void CHistoryRingBuffer<EnableRenderingInfo_t>::EnsureCapacity(int);
template void CHistoryRingBuffer<MeshGroupMaskInfo_t>::EnsureCapacity(int);
template void CHistoryRingBuffer<TransformHistory_t>::EnsureCapacity(int);

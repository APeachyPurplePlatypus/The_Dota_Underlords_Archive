// tier1/soacontainer.cpp - CSOAContainer allocation, sizing, copy, fill, and attribute setup methods.
// src: str "CSOAContainer::SetAttributeType - ERROR, trying to change type of previously-defined attribute %d!\n",
//      str "CopyAttrFrom", str "FillAttr"; public Source SDK 2013 tier1/soacontainer.cpp.
//      Matched in client.dll: 0xc14ae0 (AllocateData, 815 B), 0xc14e10 (GetConstantMemorySize, 342 B),
//      0xc14f70 (CopyAttrFrom, 880 B), 0xc152e0 (CopyAttrSlice, 274 B), 0xc15400 (CopyRegionFrom, 568 B),
//      0xc15640 (GetAllocatedMemorySize, 485 B), 0xc15830 (FillAttr, 921 B), 0xc15bd0 (FillAttrSlice, 164 B),
//      0xc16bb0 (SetAttributeType, 506 B).
// Recipe: tier1 area, toolset 14.29.30148 valve /Ob3 /fp:fast.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <xmmintrin.h>

#define TIER0_TSLIST_INLINE_CTOR
#define TIER1_CALLQUEUE_INLINE_DTOR
#include "source2/tier0_memalloc_iface.h"
#include "source2/tier1/callqueue.h"
#include "source2/tier1/soacontainer.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
extern IThreadPool* g_pSOAThreadPool;                                 // src: client.dll:0x112de18; guess: name

template <typename T>
static inline T SOAMin(T a, T b) {
    return a < b ? a : b;
}

template <typename T>
static inline T SOAMax(T a, T b) {
    return a > b ? a : b;
}

static size_t s_nDataTypeSizes[8] = { 4, 12, 4, 8, 8, 0, 1, 0 }; // src: client.dll:0x104eb00
static uint8_t s_Zeroes[64];                                     // src: client.dll:0x112de50; guess: name

static inline void* SOA_MemAllocAligned16(size_t nSize) {
    uintptr_t pRaw = reinterpret_cast<uintptr_t>(g_pMemAlloc->RegionAlloc(0x36, nSize + 16 + sizeof(void*) - 1));
    uintptr_t pAligned = (pRaw + 16 + sizeof(void*) - 1) & ~static_cast<uintptr_t>(15);
    *(reinterpret_cast<uintptr_t*>(pAligned) - 1) = pRaw;
    return reinterpret_cast<void*>(pAligned);
}

static inline size_t SOA_FieldMemorySize(const CSOAContainer* pSelf, int nField) {
    EAttributeDataType nType = pSelf->m_nDataType[nField];
    if (nType == ATTRDATATYPE_NONE) {
        return 0;
    }
    size_t nElemSize = s_nDataTypeSizes[nType];
    if (pSelf->m_nFieldPresentMask & (1 << nField)) {
        return static_cast<size_t>(pSelf->m_nSlices) * pSelf->m_nPaddedColumns * pSelf->m_nRows * nElemSize;
    }
    return nElemSize << 2;
}

static inline size_t SOA_FieldMemorySizeDirect(const CSOAContainer* pSelf, int nField) {
    if (pSelf->m_nDataType[nField] == ATTRDATATYPE_NONE) {
        return 0;
    }
    if (pSelf->m_nFieldPresentMask & (1 << nField)) {
        return static_cast<size_t>(pSelf->m_nPaddedColumns) * s_nDataTypeSizes[pSelf->m_nDataType[nField]] * pSelf->m_nRows * pSelf->m_nSlices;
    }
    return 4 * s_nDataTypeSizes[pSelf->m_nDataType[nField]];
}

// src: client.dll:0xc14e10 (342 B)
size_t CSOAContainer::GetConstantMemorySize() const {
    size_t nTotal = 0;
    for (int i = 0; i < MAX_SOA_FIELDS; ++i) {
        if (m_nDataType[i] != ATTRDATATYPE_NONE && !(m_nFieldPresentMask & (1 << i))) {
            nTotal += SOA_FieldMemorySizeDirect(this, i);
        }
    }
    return nTotal;
}

// src: client.dll:0xc15640 (485 B)
size_t CSOAContainer::GetAllocatedMemorySize() const {
    size_t nTotal = 0;
    for (int i = 0; i < MAX_SOA_FIELDS; ++i) {
        if (m_nFieldPresentMask & (1 << i)) {
            nTotal += SOA_FieldMemorySizeDirect(this, i);
        }
    }
    return nTotal;
}

// src: client.dll:0xc14ae0 (815 B)
void CSOAContainer::AllocateData(int nCols, int nRows, int nSlices) {
    m_nColumns = nCols;
    m_nRows = nRows;
    m_nSlices = nSlices;
    m_nPaddedColumns = (nCols + 3) & ~3;
    m_nNumQuadsPerRow = m_nPaddedColumns >> 2;

    size_t nAllocSize = GetAllocatedMemorySize();
    if (nAllocSize) {
        m_pDataMemory = static_cast<uint8_t*>(SOA_MemAllocAligned16(nAllocSize));
    }

    size_t nConstSize = GetConstantMemorySize();
    if (nConstSize) {
        m_pConstantDataMemory = static_cast<uint8_t*>(SOA_MemAllocAligned16(nConstSize));
        memset(m_pConstantDataMemory, 0, nConstSize);
    }

    uint8_t* pCurPtr = m_pDataMemory;
    uint8_t* pConstPtr = m_pConstantDataMemory;
    for (int i = 0; i < MAX_SOA_FIELDS; ++i) {
        if (m_nDataType[i] == ATTRDATATYPE_NONE) {
            m_pFieldData[i] = s_Zeroes;
            m_nStrideInBytes[i] = 0;
            m_nRowByteStride[i] = 0;
            m_nSliceByteStride[i] = 0;
        } else if (m_nFieldPresentMask & (1 << i)) {
            m_pFieldData[i] = pCurPtr;
            m_nStrideInBytes[i] = s_nDataTypeSizes[m_nDataType[i]];
            m_nRowByteStride[i] = m_nPaddedColumns * m_nStrideInBytes[i];
            m_nSliceByteStride[i] = m_nRows * m_nRowByteStride[i];
            pCurPtr += SOA_FieldMemorySize(this, i);
        } else {
            m_pFieldData[i] = pConstPtr;
            m_nStrideInBytes[i] = 0;
            m_nRowByteStride[i] = 0;
            m_nSliceByteStride[i] = 0;
            pConstPtr += SOA_FieldMemorySize(this, i);
        }
    }

    m_nThreadingMode = (m_nRows * m_nColumns > 256) ? 1 : 0;
}

// src: client.dll:0xc16bb0 (506 B, 4 ch)
void CSOAContainer::SetAttributeType(int nAttrIdx, EAttributeDataType eDataType, bool bAllocateMemory) {
    if (!m_pDataMemory) {
        if (eDataType != ATTRDATATYPE_NONE && bAllocateMemory) {
            m_nFieldPresentMask |= (1 << nAttrIdx);
        } else {
            m_nFieldPresentMask &= ~(1 << nAttrIdx);
        }
        m_nDataType[nAttrIdx] = eDataType;
    } else {
        if (m_nDataType[nAttrIdx] != ATTRDATATYPE_NONE && m_nStrideInBytes[nAttrIdx] != 0) {
            if (m_nDataType[nAttrIdx] == eDataType) {
                return;
            }
            Warning("CSOAContainer::SetAttributeType - ERROR, trying to change type of previously-defined attribute %d!\n", nAttrIdx);
            return;
        }
        m_nDataType[nAttrIdx] = eDataType;
        if (bAllocateMemory) {
            m_nFieldPresentMask |= (1 << nAttrIdx);
            m_nStrideInBytes[nAttrIdx] = s_nDataTypeSizes[eDataType];
            m_nRowByteStride[nAttrIdx] = m_nPaddedColumns * m_nStrideInBytes[nAttrIdx];
            m_nSliceByteStride[nAttrIdx] = m_nRows * m_nRowByteStride[nAttrIdx];
        } else {
            m_nStrideInBytes[nAttrIdx] = 0;
            m_nRowByteStride[nAttrIdx] = 0;
            m_nSliceByteStride[nAttrIdx] = 0;
        }
        size_t nSize = SOA_FieldMemorySize(this, nAttrIdx);
        uint8_t* pMem = nSize ? static_cast<uint8_t*>(SOA_MemAllocAligned16(nSize)) : nullptr;
        m_pExtraFieldMemory[nAttrIdx] = pMem;
        m_pFieldData[nAttrIdx] = pMem;
        if (!bAllocateMemory) {
            memset(pMem, 0, SOA_FieldMemorySize(this, nAttrIdx));
        }
    }
}

// src: client.dll:0xc152e0 (274 B, 3 ch)
void CSOAContainer::CopyAttrSlice(int nStartRow, int nNumRows, int nStartSlice, int nEndSlice, const CSOAContainer* pSrc, int nDstAttr, int nSrcAttr) {
    for (int nSlice = nStartSlice; nSlice < nEndSlice; ++nSlice) {
        memcpy(
            RowPtr(nDstAttr, nStartRow, nSlice),
            pSrc->RowPtr(nSrcAttr, nStartRow, nSlice),
            nNumRows * m_nRowByteStride[nDstAttr]);
    }
}

// src: client.dll:0xc15400 (568 B, 3 ch)
void CSOAContainer::CopyRegionFrom(const CSOAContainer* pSrc, int nSrcMinX, int nSrcMaxX, int nSrcMinY, int nSrcMaxY, int nSrcMinZ, int nSrcMaxZ, int nDstX, int nDstY, int nDstZ) {
    struct CAttrMaskIter {
        int m_nField;
        const CSOAContainer* m_pOwner;
        void FindNext() {
            for (; m_nField < MAX_SOA_FIELDS; ++m_nField) {
                if (m_pOwner->m_nFieldPresentMask & (1 << m_nField)) {
                    return;
                }
            }
            m_nField = -1;
        }
        CAttrMaskIter(const CSOAContainer* p) : m_nField(0), m_pOwner(p) { FindNext(); }
        int Next() {
            if (m_nField != -1) {
                ++m_nField;
                FindNext();
            }
            return m_nField;
        }
    };
    CAttrMaskIter it(this);
    for (int nAttr = it.m_nField; nAttr != -1; nAttr = it.Next()) {
        size_t nCopyBytes = (nSrcMaxX - nSrcMinX + 1) * m_nStrideInBytes[nAttr];
        for (int z = nSrcMinZ; z <= nSrcMaxZ; ++z) {
            int nDstCurZ = nDstZ + (z - nSrcMinZ);
            for (int y = nSrcMinY; y <= nSrcMaxY; ++y) {
                int nDstCurY = nDstY + (y - nSrcMinY);
                memcpy(
                    RowPtr(nAttr, nDstCurY, nDstCurZ) + nDstX * m_nStrideInBytes[nAttr],
                    pSrc->RowPtr(nAttr, y, z) + nSrcMinX * m_nStrideInBytes[nAttr],
                    nCopyBytes);
            }
        }
    }
}

// src: client.dll:0xc15bd0 (164 B, 3 ch, 0 relocs)
void CSOAContainer::FillAttrSlice(int nStartRow, int nNumRows, int nStartSlice, int nEndSlice, int nAttr, fltx4 fl4Val) {
    for (int nSlice = nStartSlice; nSlice < nEndSlice; ++nSlice) {
        fltx4* pDst = reinterpret_cast<fltx4*>(RowPtr(nAttr, nStartRow, nSlice));
        int nRows = nNumRows;
        do {
            int nQuads = m_nNumQuadsPerRow;
            do {
                *pDst++ = fl4Val;
            } while (--nQuads);
        } while (--nRows);
    }
}

// src: client.dll:0xc14f70 (880 B, 3 ch)
void CSOAContainer::CopyAttrFrom(const CSOAContainer* pSrc, int nDstAttr, int nSrcAttr) {
    if (nSrcAttr == -1) {
        nSrcAttr = nDstAttr;
    }
    if (m_nThreadingMode == 0) {
        memcpy(m_pFieldData[nDstAttr], pSrc->m_pFieldData[nSrcAttr], SOA_FieldMemorySize(this, nDstAttr));
    } else {
        CCallQueue queue;
        for (int nRow = 0; nRow < m_nRows;) {
            int nStep = SOAMax(1, m_nRows / 32);
            int nRem = SOAMin(nStep, m_nRows - nRow);
            queue.QueueCall(this, &CSOAContainer::CopyAttrSlice, nRow, nRem, 0, m_nSlices, pSrc, nDstAttr, nSrcAttr);
            nRow += nRem;
        }
        queue.ParallelCallQueued("CopyAttrFrom", g_pSOAThreadPool);
    }
}

// src: client.dll:0xc15830 (921 B, 7 ch)
void CSOAContainer::FillAttr(int nAttr, float flVal) {
    if (!(m_nFieldPresentMask & (1 << nAttr))) {
        *reinterpret_cast<fltx4*>(m_pFieldData[nAttr]) = _mm_set1_ps(flVal);
        return;
    }
    if (m_nThreadingMode == 0) {
        FillAttrSlice(0, m_nRows, 0, m_nSlices, nAttr, _mm_set1_ps(flVal));
        return;
    }
    CCallQueue queue;
    for (int nRow = 0; nRow < m_nRows;) {
        int nStep = SOAMax(1, m_nRows / 32);
        int nRem = SOAMin(nStep, m_nRows - nRow);
        queue.QueueCall(this, &CSOAContainer::FillAttrSlice, nRow, nRem, 0, m_nSlices, nAttr, _mm_set1_ps(flVal));
        nRow += nRem;
    }
    queue.ParallelCallQueued("FillAttr", g_pSOAThreadPool);
}

#pragma once
// src: str "CSOAContainer::SetAttributeType - ERROR, trying to change type of previously-defined attribute %d!\n"
//      (client.dll:0xc16bb0); str "CopyAttrFrom" (client.dll:0xc14f70), "FillAttr" (client.dll:0xc15830),
//      "lineartogamma" (client.dll:0xc16db0); public Source SDK 2013 public/tier1/soacontainer.h.
// Canonical Source 2 tier1 CSOAContainer header.

#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

typedef __m128 fltx4;

// src: public SDK public/tier1/soacontainer.h EAttributeDataType; sizes verified at client.dll:0xc14ae0, 0xc14e10, 0xc15640, 0xc16bb0
enum EAttributeDataType {
    ATTRDATATYPE_NONE = -1,
    ATTRDATATYPE_FLOAT = 0,
    ATTRDATATYPE_VECTOR = 1,
    ATTRDATATYPE_INT = 2,
    ATTRDATATYPE_POINTER = 3,
    ATTRDATATYPE_UINT64 = 4,
    ATTRDATATYPE_UNUSED5 = 5, // guess: unused slot (size 0 in type-size table)
    ATTRDATATYPE_UINT8 = 6,
};

// src: public SDK public/tier1/soacontainer.h CSOAContainer; layout verified against
//      client.dll:0xc14ae0 (AllocateData), 0xc14e10 (GetConstantMemorySize), 0xc14f70 (CopyAttrFrom),
//      0xc152e0 (CopyAttrSlice), 0xc15400 (CopyRegionFrom), 0xc15640 (GetAllocatedMemorySize),
//      0xc15830 (FillAttr), 0xc15bd0 (FillAttrSlice), 0xc16bb0 (SetAttributeType), 0xc16db0 (LinearToGamma).
class CSOAContainer {
public:
    static const int MAX_SOA_FIELDS = 32;

    size_t GetAllocatedMemorySize() const;
    size_t GetConstantMemorySize() const;
    void AllocateData(int nCols, int nRows, int nSlices);
    void SetAttributeType(int nAttrIdx, EAttributeDataType eDataType, bool bAllocateMemory);
    void CopyAttrFrom(const CSOAContainer* pSrc, int nDstAttr, int nSrcAttr = -1);
    void CopyAttrSlice(int nStartRow, int nNumRows, int nStartSlice, int nEndSlice, const CSOAContainer* pSrc, int nDstAttr, int nSrcAttr); // guess: name
    void CopyRegionFrom(const CSOAContainer* pSrc, int nSrcMinX, int nSrcMaxX, int nSrcMinY, int nSrcMaxY, int nSrcMinZ, int nSrcMaxZ, int nDstX, int nDstY, int nDstZ);
    void FillAttr(int nAttr, float flVal);
    void FillAttrSlice(int nStartRow, int nNumRows, int nStartSlice, int nEndSlice, int nAttr, fltx4 fl4Val); // guess: name
    void LinearToGamma(uint32_t nAttrMask);
    void LinearToGammaSlice(CSOAContainer* pSrc, int nSrcAttr, int nDstAttr, int nStartRow, int nNumRows, int nStartSlice, int nEndSlice); // guess: name

    uint8_t* RowPtr(int nAttr, int nRow, int nSlice) const {
        return m_pFieldData[nAttr] + nRow * m_nRowByteStride[nAttr] + nSlice * m_nSliceByteStride[nAttr];
    }

    int m_nColumns;                                     // +0x000
    int m_nRows;                                        // +0x004
    int m_nSlices;                                      // +0x008
    int m_nPaddedColumns;                               // +0x00c
    int m_nNumQuadsPerRow;                              // +0x010
    uint8_t* m_pDataMemory;                             // +0x018
    uint8_t* m_pFieldData[MAX_SOA_FIELDS];              // +0x020
    EAttributeDataType m_nDataType[MAX_SOA_FIELDS];     // +0x120
    size_t m_nStrideInBytes[MAX_SOA_FIELDS];            // +0x1a0
    size_t m_nRowByteStride[MAX_SOA_FIELDS];            // +0x2a0
    size_t m_nSliceByteStride[MAX_SOA_FIELDS];          // +0x3a0
    uint32_t m_nFieldPresentMask;                       // +0x4a0
    uint8_t* m_pConstantDataMemory;                     // +0x4a8
    uint8_t* m_pExtraFieldMemory[MAX_SOA_FIELDS];       // +0x4b0 (guess: name; per-attribute overflow allocations in SetAttributeType)
    int m_nThreadingMode;                               // +0x5b0 (guess: name; 0 = single-threaded, 1 = CCallQueue parallel)
};

static_assert(offsetof(CSOAContainer, m_pDataMemory) == 0x018, "CSOAContainer::m_pDataMemory offset");
static_assert(offsetof(CSOAContainer, m_pFieldData) == 0x020, "CSOAContainer::m_pFieldData offset");
static_assert(offsetof(CSOAContainer, m_nDataType) == 0x120, "CSOAContainer::m_nDataType offset");
static_assert(offsetof(CSOAContainer, m_nStrideInBytes) == 0x1a0, "CSOAContainer::m_nStrideInBytes offset");
static_assert(offsetof(CSOAContainer, m_nRowByteStride) == 0x2a0, "CSOAContainer::m_nRowByteStride offset");
static_assert(offsetof(CSOAContainer, m_nSliceByteStride) == 0x3a0, "CSOAContainer::m_nSliceByteStride offset");
static_assert(offsetof(CSOAContainer, m_nFieldPresentMask) == 0x4a0, "CSOAContainer::m_nFieldPresentMask offset");
static_assert(offsetof(CSOAContainer, m_pConstantDataMemory) == 0x4a8, "CSOAContainer::m_pConstantDataMemory offset");
static_assert(offsetof(CSOAContainer, m_pExtraFieldMemory) == 0x4b0, "CSOAContainer::m_pExtraFieldMemory offset");
static_assert(offsetof(CSOAContainer, m_nThreadingMode) == 0x5b0, "CSOAContainer::m_nThreadingMode offset");
static_assert(sizeof(CSOAContainer) == 0x5b8, "CSOAContainer size");

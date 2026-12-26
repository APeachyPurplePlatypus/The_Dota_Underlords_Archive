// src: schema CNavVolumeVector (sizeof=0xa0, scope=navlib, base=CNavVolume); ops dispatcher server.dll:0xbad470 (300 B)
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/navlib_volumes.h"

extern void* operator new(size_t nSize);

struct CSchemaClassBinding;

struct CNavAreaPtrVector {
    CNavAreaPtrVector& operator=(const CNavAreaPtrVector& rhs); // src: server.dll:0x44db50

    int32_t m_Size;
    uint32_t m_nAlign04;
    CNavArea** m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
};
static_assert(sizeof(CNavAreaPtrVector) == 0x18, "CNavAreaPtrVector size");

class CNavVolumeSchemaBase {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)
    virtual ~CNavVolumeSchemaBase();                      // slot 1 (+0x08)

    CNavVolumeSchemaBase& operator=(const CNavVolumeSchemaBase& rhs); // src: server.dll:0x44d5d0

    CNavMesh* m_pNavMesh;      // +0x08
    uint32_t m_nFlags;         // +0x10
    uint32_t m_nSearchLimit;   // +0x14
    int m_nDebugLevel;         // +0x18
    bool m_bHasFilter;         // +0x1c
    NavAreaFilter_t m_Filter;  // +0x20..+0x78
};
static_assert(sizeof(CNavVolumeSchemaBase) == 0x78, "CNavVolumeSchemaBase size");

class CNavVolumeVector : public CNavVolumeSchemaBase {
public:
    CNavVolumeVector(CNavMesh* pMesh = nullptr, uint32_t nFlags = 7); // src: server.dll:0xbaded0

    void* m_pAreas;                    // +0x78
    bool m_bHasBeenPreFiltered;        // +0x80
    CNavAreaPtrVector m_FilteredAreas; // +0x88
};
static_assert(offsetof(CNavVolumeVector, m_pAreas) == 0x78, "m_pAreas");
static_assert(offsetof(CNavVolumeVector, m_bHasBeenPreFiltered) == 0x80, "m_bHasBeenPreFiltered");
static_assert(offsetof(CNavVolumeVector, m_FilteredAreas) == 0x88, "m_FilteredAreas");
static_assert(sizeof(CNavVolumeVector) == 0xa0, "CNavVolumeVector size");

void* CNavVolumeVector_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<CNavVolumeVector*>(pDst) = *static_cast<const CNavVolumeVector*>(pSrc);
        return pDst;
    case 2:
        return new CNavVolumeVector();
    case 3:
        delete static_cast<CNavVolumeVector*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) CNavVolumeVector();
    case 5:
        static_cast<CNavVolumeVector*>(pDst)->~CNavVolumeVector();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<CNavVolumeVector*>(pDst)->Schema_DynamicBinding();
    default:
        return nullptr;
    }
}

// src: guess - CNavMesh::CreateLadder (server.dll:0xba7a20, 365 B; SDK nav_mesh.cpp pattern, RTTI .?AVCNavMesh@@)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

class CNavArea;
class CNavMesh;
class INavGenerationState;
class INavPlaceProvider;

struct NavMeshBoundsState_t {
    Vector m_vWorldMin;
    Vector m_vWorldMax;
    float m_flGenerationStepSize;
    int m_nFileVersion;
    int m_nSubVersion;
    uint32_t m_nSaveBspSize;
    bool m_bIsLoaded;
    bool m_bIsOutOfDate;
    bool m_bIsAnalyzed;
    bool m_bIsGenerating;
    int m_nMaxPlaceId;
    void* m_pPlaceNames;
    int m_nPlaceCount;
    int m_nPlaceAlloc;
    void* m_pBlockerList;
    int m_nBlockerCount;
    int m_nBlockerAlloc;
    void* m_pCustomData;
};
static_assert(sizeof(NavMeshBoundsState_t) == 0x58, "NavMeshBoundsState_t size");

struct NavMeshSpatialGrid_t {
    void* m_pGridCells;
    int m_nGridSizeX;
    int m_nGridSizeY;
    float m_flCellSize;
    Vector m_vGridMin;
    Vector m_vGridMax;
    int m_nGridFlags;
};
static_assert(sizeof(NavMeshSpatialGrid_t) == 0x30, "NavMeshSpatialGrid_t size");

struct NavMeshAreaHashTable_t {
    void* m_pEntries;
    int m_nTableSize;
    int m_nHashMask;
    int m_nUsedCount;
    int m_nFreeHead;
    void* m_pBucketMemory;
    int m_nBucketAlloc;
    int m_nBucketGrow;
};
static_assert(sizeof(NavMeshAreaHashTable_t) == 0x28, "NavMeshAreaHashTable_t size");

class CNavLadder {
public:
    explicit CNavLadder(CNavMesh* pMesh); // src: server.dll:0xbbcde0

    Vector m_vTop;                   // +0x00
    Vector m_vBottom;                // +0x0c
    float m_flLength;                // +0x18
    float m_flWidth;                 // +0x1c
    CNavArea* m_pTopForwardArea;     // +0x20
    CNavArea* m_pTopLeftArea;        // +0x28
    CNavArea* m_pTopRightArea;       // +0x30
    CNavArea* m_pTopBehindArea;      // +0x38
    CNavArea* m_pBottomArea;         // +0x40
    int m_nPlace;                    // +0x48
    int m_nDirection;                // +0x4c
    Vector m_vNormal;                // +0x50
    uint32_t m_nLadderID;            // +0x5c
    CNavMesh* m_pNavMesh;            // +0x60
};
static_assert(sizeof(CNavLadder) == 0x68, "CNavLadder size");

class CNavMesh {
public:
    virtual ~CNavMesh();

    void BuildLadder(CNavLadder* pLadder, const Vector& vTop, const Vector& vBottom, float flWidth,
                     const Vector2D& vNormal, float flMaxHeightAboveTopArea); // src: server.dll:0xbabd30
    void CreateLadder(const Vector& vTop, const Vector& vBottom, float flWidth,
                      const Vector2D& vNormal, float flMaxHeightAboveTopArea); // src: server.dll:0xba7a20

    int m_nAreaCount;                        // +0x08
    int m_nAreaReserve;                      // +0x0c
    CNavArea** m_ppAreas;                    // +0x10
    void* m_pGridMemory;                     // +0x18
    int m_nGridAlloc;                        // +0x20
    int m_nGridGrow;                         // +0x24
    INavGenerationState* m_pGenerationState; // +0x28
    void* m_pMeshListener;                   // +0x30
    void* m_pMeshAux;                        // +0x38
    INavPlaceProvider* m_pPlaceProvider;     // +0x40
    NavMeshBoundsState_t m_BoundsState;      // +0x48..+0xa0
    NavMeshSpatialGrid_t m_SpatialGrid;      // +0xa0..+0xd0
    NavMeshAreaHashTable_t m_AreaHashTable;  // +0xd0..+0xf8
    CUtlVector<CNavLadder*> m_Ladders;       // +0xf8
};
static_assert(offsetof(CNavMesh, m_Ladders) == 0xf8, "CNavMesh::m_Ladders offset");

// server.dll:0xba7a20 (365 B)
void CNavMesh::CreateLadder(const Vector& vTop, const Vector& vBottom, float flWidth,
                            const Vector2D& vNormal, float flMaxHeightAboveTopArea) {
    CNavLadder* pLadder = new CNavLadder(this);
    BuildLadder(pLadder, vTop, vBottom, flWidth, vNormal, flMaxHeightAboveTopArea);
    m_Ladders.AddToTail(pLadder);
}

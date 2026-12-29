#pragma once
// Standalone Source 2 navlib multi-chunk area batch, spatial grid rebuild, mesh shift,
// and polygon corner height adjustment declarations (Phase 13 Track B).
// src: RTTI (.?AVCNavMesh@@, .?AVCNavPoly@@, .?AVCNavArea@@ in server.dll);
//      verified against server.dll:0xba7d90 (114 B, 3ch), 0xbab2d0 (152 B, 3ch),
//      0xbab9e0 (161 B, 3ch), 0xbac150 (134 B, 3ch), 0xbb5560 (129 B, 3ch, exact-refs).
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`;
//                   reads navlib_volumes.h, navlib_ext.h, navlib_p12.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/navlib_volumes.h"
#include "source2/navlib_ext.h"
#include "source2/navlib_p12.h"

class CNavMeshAreaBatch;

// src: server.dll:0xba7d90, 0xbab9e0 (nav area batch helpers on CNavArea layout)
class CNavAreaMeshOps : public CNavArea {
public:
    void UpdateBlocked();                                           // src: server.dll:0xbb9c20
    void SetMeshAndIndex(CNavMeshAreaBatch* pMesh, int nMeshIndex); // src: server.dll:0xbbae20
};

// src: server.dll:0xbab2d0 (CNavArea +0x72 in-grid flag used by CNavSpatialGridBuilder::Rebuild)
using NavAreaGridEntry_t = CNavArea;

struct NavAreaGridList_t {
    int32_t m_Size;
    NavAreaGridEntry_t** m_ppAreas;
};

// src: server.dll:0xbbc700 (computes AABB over nav area list)
extern void ComputeNavAreasBounds(NavAreaGridList_t* pAreas, NavBoundsBox_t* pBounds);

// src: server.dll:0xbab2d0 (152 B, 3ch: 0xbab2d0, 0xbab2fe, 0xbab35d)
struct CNavSpatialGridBuilder : public NavSpatialGridView_t {
    void ClearGrid();                                         // src: server.dll:0xbab3e0
    void AllocateGrid(const Vector* pMin, const Vector* pMax); // src: server.dll:0xba6ce0
    void AddAreaToGrid(NavAreaGridEntry_t* pArea);            // src: server.dll:0xba6810
    void Rebuild(NavAreaGridList_t* pAreas);                  // src: server.dll:0xbab2d0 (152 B, 3ch)
};
static_assert(offsetof(CNavSpatialGridBuilder, m_nGridSizeX) == 0x1c, "CNavSpatialGridBuilder::m_nGridSizeX");
static_assert(offsetof(CNavSpatialGridBuilder, m_nGridSizeY) == 0x20, "CNavSpatialGridBuilder::m_nGridSizeY");

// src: server.dll:0xbab9e0 (listener interface at CNavMesh+0x30, slot 7 +0x38 OnAreaIndexMoved)
class INavMeshAreaListener {
public:
    virtual ~INavMeshAreaListener() = 0;
    virtual void OnMeshLoaded() = 0;
    virtual void OnMeshCleared() = 0;
    virtual void OnAreaAdded(CNavArea* pArea) = 0;
    virtual void OnAreaRemoved(CNavArea* pArea) = 0;
    virtual void OnAreaModified(CNavArea* pArea) = 0;
    virtual void OnAreaAttributesChanged(CNavArea* pArea) = 0;
    virtual void OnAreaIndexMoved(int nOldIndex, int nNewIndex) = 0; // slot 7 (+0x38)
};

// src: server.dll:0xba7d90 (114 B, 3ch), 0xbab9e0 (161 B, 3ch), 0xbac150 (134 B, 3ch)
class CNavMeshAreaBatch : public CNavMesh {
public:
    void OnAreasUpdated(int nCount, CNavAreaMeshOps** ppAreas) {
        NotifyAreasRemoved(nCount, reinterpret_cast<CNavArea**>(ppAreas));
    }

    void UpdateBlockedAreas(int nCount, CNavAreaMeshOps** ppAreas); // src: server.dll:0xba7d90 (114 B, 3ch)
    void RemoveNavArea(CNavAreaMeshOps* pArea);                     // src: server.dll:0xbab9e0 (161 B, 3ch)
    void ShiftAllAreas(const Vector& vDelta);                       // src: server.dll:0xbac150 (134 B, 3ch)

private:
    inline void FastRemoveAreaSlot(int nIdx) {
        m_areas.FastRemove(nIdx);
    }
};
static_assert(offsetof(CNavMeshAreaBatch, m_areas) == 0x08, "CNavMeshAreaBatch::m_areas");
static_assert(offsetof(CNavMeshAreaBatch, m_pMeshListener) == 0x30, "CNavMeshAreaBatch::m_pMeshListener");

// src: server.dll:0xbb5560 (129 B, 3ch, exact-refs; recursive polygon corner height adjustment)
class CNavPolyCornerAdjust {
public:
    virtual void OnGeometryChanged(); // slot 0 (+0x00)

    void AdjustCornerHeight(int nCorner, float flDelta); // src: server.dll:0xbb5560 (129 B, 3ch, exact-refs)

    Vector m_aVerts[8];  // +0x08..+0x68
    float m_flArea;      // +0x68
    int8_t m_nVertCount; // +0x6c
};
static_assert(offsetof(CNavPolyCornerAdjust, m_nVertCount) == 0x6c, "CNavPolyCornerAdjust::m_nVertCount");

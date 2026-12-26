#pragma once
// Standalone Source 2 server navlib batch area removal notification declarations (Phase 16 Track B).
// src: RTTI (.?AVCNavMesh@@, .?AVCNavArea@@ in server.dll);
//      verified against server.dll:0xbaba90 (CNavMesh::OnAreasRemoved, 288 B, 3ch).
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`;
//                   reads navlib_volumes.h and navlib_p15.h read-only; 0 opaque filler).

#include <stddef.h>
#include <stdint.h>

#include "source2/navlib_volumes.h"
#include "source2/navlib_p15.h"

extern void SortNavAreaPtrs(CNavArea** pBegin, CNavArea** pEnd, int64_t nCount, int nUnused); // src: server.dll:0xa506d0
extern void NavSpatialGridRemoveArea(NavMeshSpatialGrid_t* pGrid, CNavArea* pArea);          // src: server.dll:0xbab4d0
extern void NavAreaHashRemove(NavMeshAreaHashTable_t* pTable, uint32_t nID, uint32_t nHash); // src: server.dll:0x4152d0

// src: server.dll:0xbabad4 (place provider batch removal callback at slot 1 +0x08)
class INavPlaceProviderBatch {
public:
    virtual ~INavPlaceProviderBatch() = 0;
    virtual void OnAreasRemoved(int nCount, CNavArea** ppAreas) = 0; // slot 1 (+0x08)
};

// src: server.dll:0xbabae8 (mesh listener batch removal callback at slot 6 +0x30)
class INavMeshListenerBatch {
public:
    virtual ~INavMeshListenerBatch() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void OnAreasRemoved(int nCount, CNavArea** ppAreas) = 0; // slot 6 (+0x30)
};

// src: server.dll:0xbaba90 (derives from navlib_volumes.h CNavMesh; 0 opaque filler)
class CNavMeshBatchRemove : public CNavMesh {
public:
    void OnAreasRemoved(int nCount, CNavArea** ppAreas); // src: server.dll:0xbaba90 (288 B, 3ch)
};
static_assert(offsetof(CNavMeshBatchRemove, m_pNavEditor) == 0x28, "CNavMeshBatchRemove::m_pNavEditor");
static_assert(offsetof(CNavMeshBatchRemove, m_pMeshListener) == 0x30, "CNavMeshBatchRemove::m_pMeshListener");
static_assert(offsetof(CNavMeshBatchRemove, m_pPlaceProvider) == 0x40, "CNavMeshBatchRemove::m_pPlaceProvider");
static_assert(offsetof(CNavMeshBatchRemove, m_SpatialGrid) == 0xa0, "CNavMeshBatchRemove::m_SpatialGrid");
static_assert(offsetof(CNavMeshBatchRemove, m_AreaHashTable) == 0xd0, "CNavMeshBatchRemove::m_AreaHashTable");

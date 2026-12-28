// src: disasm server.dll:0xa23b70 (357 B, 5 chunks), 0xa2b180 (495 B, 3 chunks), 0xa2bd70 (1203 B, 5 chunks);
//      header work/include/source2/server_nav_obstruction_manager.h (CNavObstacleSplit2).
// src: guess - ClearSplitState, RemoveIgnoredObstacle, and member names inferred from container drain and reset sequences.
#define GAME_DLL
#include "source2/server_nav_obstruction_manager.h"
#include "source2/server_curtime.h"
#include "source2/navlib_volumes.h"

// src: public/tier1/generichash.h (HashInt64)
static inline uint32_t HashInt64(uint64_t h) {
    h = (~h) + (h << 21);
    h = h ^ (h >> 24);
    h = (h + (h << 3)) + (h << 8);
    h = h ^ (h >> 14);
    h = (h + (h << 2)) + (h << 4);
    h = h ^ (h >> 28);
    h = h + (h << 31);
    return static_cast<uint32_t>(h);
}

// server.dll:0xa2b180 (495 B, 3 chunks)
void CNavObstacleSplit2::RemoveIgnoredObstacle() {
    if (m_htObstacles.m_nCount == 0)
        return;
    int h = m_htObstacles.LookupKey(m_nNextGeneration, HashInt64(m_nNextGeneration));
    if (h != -1) {
        h = static_cast<int>(m_htObstacles.NextHandle(static_cast<unsigned int>(h)));
    }
    if (h == -1) {
        h = static_cast<int>(m_htObstacles.FirstHandle());
        if (h == -1)
            return;
    }
    m_nNextGeneration = m_htObstacles.m_table.Base()[h].m_KV.m_Key;
    NavSplit2Obstacle_t* pEntry = m_htObstacles.Element(static_cast<unsigned int>(h));
    if (!pEntry)
        return;
    INavObstacle* pObstacle = pEntry->m_pObstacle;
    if (!pObstacle)
        return;
    CBaseEntity* pEnt = dynamic_cast<CBaseEntity*>(pObstacle);
    if (!pEnt)
        return;
    if (CurTime() <= pEnt->m_flNavIgnoreUntilTime) {
        RemoveObstacle(pObstacle);
    }
}

void CNavObstacleSplit2::Reset() {
    ClearSplitState();
    for (uint64_t nId : m_vecTrackedObstacles) {
        m_treeDirtyObstacles.InsertKey(nId);
    }
    RebuildAll();
    CNavMesh* pMesh = g_pTheNavMesh;
    m_vecDirtyRegions.RemoveAll();
    if (pMesh) {
        int nHulls = pMesh->m_generationParams.m_nHullCount;
        for (int i = 0; i < nHulls; ++i) {
            float flRad = pMesh->m_generationParams.m_flHullRadius[i];
            NavSplit2HullInfo_t& info = m_aHullInfo[i];
            info.m_flMinRadius = flRad;
            info.m_flMaxRadius = flRad;
            info.m_nCount = 0;
        }
        m_nHullCount = nHulls;
    } else {
        m_nHullCount = 0;
    }
}

void CNavObstacleSplit2::ClearSplitState() {
    for (unsigned int i = 0; i < m_mapActiveNodes.MaxElement(); ++i) {
        if (m_mapActiveNodes.IsValidIndex(i)) {
            void* pVal = m_mapActiveNodes[i].m_pValue;
            m_nodePool.m_vecFree.AddToTail(pVal);
        }
    }
    m_mapActiveNodes.RemoveAll();

    unsigned int nCount = m_mapSplitAreas.Count();
    for (unsigned int i = 0; i < m_mapSplitAreas.MaxElement(); ++i) {
        if (m_mapSplitAreas.IsValidIndex(i)) {
            void* pVal = m_mapSplitAreas[i].m_pValue;
            m_areaLists.m_vecPendingRemove.AddToTail(pVal);
        }
    }
    m_areaLists.ApplyPending();
    m_mapSplitAreas.RemoveAll();
    m_htAreaIndex.RemoveAll();

    if (nCount != 0 && g_pTheNavMesh) {
        for (CNavArea* pArea : g_pTheNavMesh->m_areas) {
            pArea->m_nAreaState84 &= ~0x140u;
            pArea->m_nUnknownAC = 0;
        }
    }
}

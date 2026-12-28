// src: server.dll:0xa1da80, called by CNavObstructionManager (nav_obstruction_manager.cpp); public SDK tier1/utlvector.h.
#define GAME_DLL
#include "source2/server_nav_obstruction_manager.h"

#include "source2/navlib_volumes.h"

// server.dll:0xa1da80 (380 B)
void CNavMeshRegionIndex::AddObstacle(INavObstacle* pObstacle) {
    uint64_t nObstacleId = pObstacle->GetNavObstacleEntIndex();
    NavObstacleBounds_t bounds;
    pObstacle->GetObstacleBounds(&bounds.m_vecOrigin, &bounds.m_vecMins, &bounds.m_vecMaxs, &bounds.m_angRotation);
    m_vecObstacles.Insert(pObstacle);
    if (!g_pTheNavMesh)
        return;

    if (pObstacle->GetObstacleType() == OBSTACLE_REGION) {
        SetRegion(pObstacle, nObstacleId, bounds, -1, pObstacle->IsNavObstructionEnabled());
        return;
    }
    int nHulls = g_pTheNavMesh->m_generationParams.m_nHullCount;
    for (int nHull = 0; nHull < nHulls; ++nHull)
        SetRegion(pObstacle, HullRegionId(nObstacleId, nHull), bounds, nHull, pObstacle->IsNavObstructionEnabled());
}

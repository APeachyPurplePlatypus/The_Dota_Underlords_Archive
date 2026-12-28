// src: RTTI and str as named in server_nav_obstruction_manager.h; public Source SDK game/server/nav_entities.cpp (BlockNav, UnblockNav).
// /GL group: the constructor call without a this pointer and the kept rcx between the two RemoveAll calls need the bodies in one link.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/nav_obstruction_manager_ctor.inl"
#include "source2/server_func_nav_blocker.h"
#include "source2/server_nav_obstacle_entity.h"

// server.dll:0xa1a4e0 (574 B)
CNavObstructionManager::~CNavObstructionManager() {
    delete m_pCellTables;
    delete m_pBlockMgr;
    delete m_pRegistry;
    delete m_pRegionIndex;
    delete m_pGenRt;
    delete m_pSplit2;
}

void CNavIdPairIndex::RemoveAll() {
    m_byFirst.RemoveAll();
    m_bySecond.RemoveAll();
}

void CNavIdPairCostIndex::RemoveAll() {
    m_byFirst.RemoveAll();
    m_bySecond.RemoveAll();
    m_ids.RemoveAll();
}

// server.dll:0xa1b380 (209 B)
void CNavObstructionManager::ResetForNewMesh() {
    m_pRegistry->Reset();
    m_pSplit2->Reset();
    m_pBlockMgr->m_ObstacleMap.RemoveAll();
    m_pCellTables->ClearCells();
}

// server.dll:0xa1af50 (127 B)
void CNavObstructionManager::ResetAndAddObstacles() {
    m_pRegistry->Reset();
    m_pSplit2->Reset();
    m_pCellTables->Refresh();
    m_pRegionIndex->AddAllObstacles();
}

// server.dll:0xa1b0e0 (150 B)
void CNavObstructionManager::ResetAndClear() {
    m_pRegistry->Reset();
    m_pSplit2->Reset();
    m_pBlockMgr->m_ObstacleMap.RemoveAll();
    m_pCellTables->Clear();
    m_pRegionIndex->Clear();
}

// server.dll:0xa1b460 (133 B)
void CNavObstructionManager::ResetLinksAndBlocks() {
    m_pRegistry->Reset();
    m_pSplit2->Reset();
    m_pBlockMgr->m_ObstacleMap.RemoveAll();
}

// server.dll:0xa01dd0 (286 B)
void CFuncNavBlocker::BlockNav() {
    m_bDisabled = false;
    if (m_pObstacle) {
        m_pObstacle->m_bEnabled = true;
        CNavObstructionManager::Instance().RegisterObstacle(m_pObstacle);
    }
}

// server.dll:0xa01ef0 (286 B)
void CFuncNavBlocker::UnblockNav() {
    m_bDisabled = true;
    if (m_pObstacle) {
        m_pObstacle->m_bEnabled = false;
        CNavObstructionManager::Instance().RegisterObstacle(m_pObstacle);
    }
}

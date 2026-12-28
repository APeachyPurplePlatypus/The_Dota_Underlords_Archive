// The constructor, for every link that has a caller of it: it writes the static manager without using its this pointer.
#include "source2/server_nav_obstruction_manager.h"

void operator delete(void* pMem, size_t nSize) noexcept; // server.dll:0xb7f090

// server.dll:0xa19f90 (1,358 B)
CNavObstructionManager::CNavObstructionManager()
    : m_pCellTables(new CNavMeshCellTables),
      m_pBlockMgr(new CNavObstacleBlockMgr),
      m_pGenRt(new CNavObstacleGenRt),
      m_pRegionIndex(new CNavMeshRegionIndex),
      m_pRegistry(new CNavObstacleRegistry),
      m_pSplit2(new CNavObstacleSplit2) {}

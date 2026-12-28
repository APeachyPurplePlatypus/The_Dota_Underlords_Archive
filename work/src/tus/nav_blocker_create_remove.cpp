// src: RTTI and data description as named in server_func_nav_blocker.h; public Source SDK game/server/nav_entities.cpp.
// /GL group of its own: BlockNav and UnblockNav (nav_obstruction_manager.cpp) are only declared here. The shipped code calls them; with
// their bodies in the link the linker expands them (UpdateOnRemove 773 B, CreateObstacle 664 B). Why the shipped link kept the calls
// is not known.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/nav_obstruction_manager_ctor.inl"
#include "source2/server_func_nav_blocker.h"
#include "source2/server_nav_obstacle_entity.h"

// server.dll:0xa019b0 (173 B)
void CFuncNavBlocker::UpdateOnRemove() {
    UnblockNav();
    if (m_pObstacle) {
        CNavObstructionManager::Instance().UnregisterObstacle(m_pObstacle);
        delete m_pObstacle;
        m_pObstacle = nullptr;
    }
    CBaseModelEntity::UpdateOnRemove();
}

// server.dll:0xa01c60 (367 B)
void CFuncNavBlocker::CreateObstacle() {
    m_pObstacle = new CNavObstacleEntity;
    m_pObstacle->Init(this, CNavObstructionManager::OBSTACLE_SPLIT, false, false);
    CNavObstructionManager::Instance().RegisterObstacle(m_pObstacle);
    if (!m_bDisabled)
        BlockNav();
}

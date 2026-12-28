// src: RTTI (.?AVCNavObstructionManager@@, .?AVCFuncNavBlocker@@ in server.dll);
//      server.dll:0xa1ac50 (CNavObstructionManager::DebugDrawObstructions, 760 B, 7 chunks),
//      server.dll:0xa1b850 (CNavObstructionManager::UnregisterObstacle, 381 B, 1 chunk),
//      server.dll:0xa20bf0 (CNavObstacleGenRt::RemoveObstacle, 538 B, 7 chunks),
//      server.dll:0xa1ccb0 (NavRegionTree_t::CollectRegions, 497 B, 1 chunk),
//      server.dll:0xa017a0 (CFuncNavBlocker::DrawDebugTextOverlays, 526 B, 3 chunks);
//      convars nav_draw_obstacles (server.dll:0x12948e8), nav_draw_recently_changed_areas (server.dll:0x1294a08).
#define GAME_DLL
#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/server_nav_obstruction_manager.h"
#include "source2/server_func_nav_blocker.h"
#include "source2/server_func_nav_obstruction.h"
#include "source2/server_nav_obstacle_entity.h"
#include "source2/navlib_volumes.h"
#include "source2/tier1/fmtstr.h"
#include "source2/debug_visualizer.h"
#include "source2/interfaces/idebugoverlay.h"

extern Vector vec3_origin;                              // src: server.dll:0x12557a0
extern ConVar nav_draw_obstacles;                       // src: str; server.dll:0x12948e8
extern ConVar nav_draw_recently_changed_areas;          // src: str; server.dll:0x1294a08
extern CUtlHashtable<uint32_t, float> g_htRecentlyChangedAreas; // src: server.dll:0x11faf58; guess: name

// server.dll:0xa1ac50 (760 B, 7 chunks)
void CNavObstructionManager::DebugDrawObstructions() {
    if (nav_draw_obstacles.GetBool()) {
        m_pRegistry->DebugDraw();
        for (CNavArea* pArea : m_pCellTables->m_vecCostAreas) {
            if (!pArea)
                continue;
            float flHeight = static_cast<float>(pArea->m_avoidanceObstacleHeight);
            if (flHeight > g_flNavStepHeight) {
                Vector vPeak = pArea->m_center;
                vPeak.z += flHeight;
                for (int i = 0; i < pArea->m_nVertCount; ++i) {
                    Vector vVert = pArea->m_aVerts[i];
                    ColorRGBA_t white = { 255, 255, 255, 255 };
                    g_pDebugOverlay->AddLineOverlayColor(vVert, vPeak, white, true, 0.0);
                }
            } else {
                NavColor32_t color = { 255, 50, 50, 255 };
                if (g_pNavAreaDebugDraw) {
                    g_pNavAreaDebugDraw->DrawArea(pArea, color, 0.0f, 1, &g_vNavVec3Origin, 0.0f);
                }
            }
        }
        m_pBlockMgr->DebugDraw();
        m_pRegionIndex->DebugDraw();
        m_pGenRt->DebugDraw();
        m_pSplit2->DebugDraw();
    }

    if (nav_draw_recently_changed_areas.GetBool()) {
        for (auto h = g_htRecentlyChangedAreas.FirstHandle(); h != g_htRecentlyChangedAreas.InvalidHandle();
             h = g_htRecentlyChangedAreas.NextHandle(h)) {
            uint32_t nAreaId = g_htRecentlyChangedAreas.m_table[h].m_KV.m_Key;
            CNavArea* pArea = g_pTheNavMesh->GetNavAreaByID(nAreaId);
            if (pArea) {
                NavColor32_t color = { 255, 60, 200, 255 };
                if (g_pNavAreaDebugDraw) {
                    g_pNavAreaDebugDraw->DrawArea(pArea, color, 0.0f, 1, &g_vNavVec3Origin, 0.0f);
                }
            }
        }
    }
}

// server.dll:0xa1b850 (381 B, 1 chunk)
void CNavObstructionManager::UnregisterObstacle(INavObstacle* pObstacle) {
    switch (pObstacle->GetObstacleType()) {
    case OBSTACLE_CELLS:
        m_pCellTables->RemoveObstacle(pObstacle);
        break;
    case OBSTACLE_REGISTRY:
        m_pRegistry->RemoveObstacle(pObstacle);
        break;
    case OBSTACLE_SPLIT:
        if (nav_obstacle_genrt.GetBool())
            m_pGenRt->RemoveObstacle(pObstacle);
        else if (nav_obstacle_use_split2.GetBool())
            m_pSplit2->RemoveObstacle(pObstacle);
        else
            m_pRegionIndex->RemoveObstacle(pObstacle, true);
        break;
    case OBSTACLE_REGION:
        m_pRegionIndex->RemoveObstacle(pObstacle, true);
        break;
    }
}

// server.dll:0xa20bf0 (538 B, 7 chunks)
void CNavObstacleGenRt::RemoveObstacle(INavObstacle* pObstacle) {
    uint64_t nId = pObstacle->GetNavObstacleEntIndex();
    int idx = m_htUnknown50.Find(nId);
    if (idx != -1) {
        Unknown50_t& tiles = m_htUnknown50.Element(idx);
        for (uint64_t nTileKey : tiles) {
            int tileIdx = m_htUnknown30.Find(nTileKey);
            if (tileIdx != -1) {
                --m_htUnknown30.Element(tileIdx).m_nRefCount;
            }
        }
    }
}

// server.dll:0xa1ccb0 (497 B, 1 chunk)
void NavRegionTree_t::CollectRegions(NavRegionNode_t* pNode, CUtlVector<CNavObstacleRegion*>* pOut) {
    if (pNode->m_pRegion && (pOut->Count() == 0 || (*pOut)[pOut->Count() - 1] != pNode->m_pRegion)) {
        pOut->AddToTail(pNode->m_pRegion);
    }
    for (int i = 0; i < 10; ++i) {
        if (pNode->m_apChildren[i]) {
            CollectRegions(pNode->m_apChildren[i], pOut);
        }
    }
    for (int i = 0; i < 2; ++i) {
        if (pNode->m_apSharedRegions[i]) {
            pOut->AddToTail(pNode->m_apSharedRegions[i]);
        }
    }
}

// server.dll:0xa017a0 (526 B, 3 chunks)
int32_t CFuncNavBlocker::DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits) {
    int32_t nOffset = Server_NavObstructionBaseDrawDebugText(this, nFlags, nDebugBits);
    if ((nFlags & 1u) != 0 && (nDebugBits & 0x4000) != 0) {
        CFmtStr str;
        bool bBlocking = (m_pObstacle != nullptr && m_pObstacle->IsNavObstructionEnabled());
        Server_NavObstructionEntityText(g_pNavObstructionDebugOverlay, this, nOffset++, str.sprintf("Blocking nav: %s", bBlocking ? "yes" : "no"), 0.0, 255, 255, 255, 255);
        AABB_t bounds;
        bounds.m_vMinBounds.x = FLT_MAX;
        bounds.m_vMinBounds.y = FLT_MAX;
        bounds.m_vMinBounds.z = FLT_MAX;
        bounds.m_vMaxBounds.x = -FLT_MAX;
        bounds.m_vMaxBounds.y = -FLT_MAX;
        bounds.m_vMaxBounds.z = -FLT_MAX;
        if (GetCollisionProp() == nullptr) {
            CGameSceneNode* pNode = m_pGameSceneNode;
            pNode->UpdateWorldSpace();
            bounds.m_vMinBounds = pNode->m_vecAbsOrigin;
            bounds.m_vMaxBounds = bounds.m_vMinBounds;
        } else {
            GetCollisionProp()->WorldSpaceAABB(&bounds.m_vMinBounds, &bounds.m_vMaxBounds);
        }
        g_pDebugOverlay->AddBoxOverlayLegacy(vec3_origin, bounds.m_vMinBounds, bounds.m_vMaxBounds, &vec3_angle,
            bBlocking ? 255 : 0, bBlocking ? 60 : 255, bBlocking ? 0 : 60, 10, static_cast<double>(0.01023f));
    }
    return nOffset;
}

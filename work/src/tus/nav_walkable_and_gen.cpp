// src: public Source SDK game/server/nav_mesh.cpp (IsEntityWalkable, CTraceFilterWalkableEntities::ShouldHitEntity),
//      game/server/nav_generate.cpp (CNavMesh::AddNode, here CNavGenerator::AddNode; SubdivideAreaX/Y);
//      server.dll:0xa010f0 (397 B, 1 chunk), server.dll:0xa0fe60 (717 B, 1 chunk),
//      server.dll:0xa0d6d0 (550 B, 3 chunks), server.dll:0xa0d900 (540 B, 3 chunks),
//      server.dll:0xa0cdb0 (499 B, 3 chunks), server.dll:0xa0cfb0 (516 B, 4 chunks),
//      server.dll:0xa17ca0 (446 B, 5 chunks), server.dll:0xa17e60 (462 B, 3 chunks).
#define GAME_DLL
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/server_nav_node.h"
#include "source2/server_nav_trace_filter.h"

static const float kNavStepHeight = 18.0f;       // src: server.dll:0xfb63a8 (SDK StepHeight)
static const float kNavDeathDrop = 400.0f;       // src: server.dll:0xfb6530 (DeathDrop * 10)
static const float kNavCliffHeight = 300.0f;     // src: server.dll:0xfb649c (SDK CliffHeight)
static const float kNavJumpCrouchHeight = 50.0f; // src: server.dll:0xfb63ac (SDK JumpCrouchHeight)
static const int kNavMeshCliff = 0x8000;         // src: public Source SDK nav.h NAV_MESH_CLIFF

// server.dll:0xa010f0 (397 B, 1 chunk)
bool CTraceFilterWalkableEntities::ShouldHitEntity(CBaseEntity* pEntity) {
    if (CTraceFilterSimple::ShouldHitEntity(pEntity)) {
        return !IsEntityWalkable(pEntity, m_flags);
    }
    return false;
}

// server.dll:0xa0fe60 (717 B, 1 chunk)
CNavNode* CNavGenerator::AddNode(
    const Vector& destPos,
    const Vector& normal,
    NavDirType dir,
    CNavNode* source,
    float obstacleHeight,
    float flObstacleStartDist,
    float flObstacleEndDist) {
    CNavNode* node = CNavNode::GetNode(destPos);
    bool bCreated = false;
    if (!node) {
        node = new CNavNode(destPos, normal, source);
        bCreated = true;
    }

    source->ConnectTo(node, dir, obstacleHeight, flObstacleStartDist, flObstacleEndDist);

    float deltaZ = source->GetPosition().z - destPos.z;
    if (fabsf(deltaZ) < kNavJumpCrouchHeight) {
        if (obstacleHeight > 0.0f) {
            obstacleHeight += deltaZ;
            if (obstacleHeight < 0.0f) {
                obstacleHeight = 0.0f;
            }
        }
        node->ConnectTo(
            source,
            OppositeDirection(dir),
            obstacleHeight,
            GenerationStepSize - flObstacleEndDist,
            GenerationStepSize - flObstacleStartDist);
        node->MarkAsVisited(OppositeDirection(dir));
    }

    if (bCreated) {
        m_pGridData = node;
    }

    node->CheckCrouch();

    for (int d = NORTH; d < NUM_DIRECTIONS; ++d) {
        Vector nodePos = node->GetPosition();
        Vector toPos = nodePos;
        NavDirType checkDir = static_cast<NavDirType>(d);
        AddDirectionVector(&toPos, checkDir, GenerationStepSize);

        trace_t trace;
        if (TraceAdjacentNode(0, nodePos, toPos, &trace, kNavDeathDrop * 10.0f) && !trace.m_bStartInSolid) {
            float cliffDeltaZ = nodePos.z - trace.m_vEndPos.z;
            if (cliffDeltaZ > kNavCliffHeight) {
                node->SetAttributes(kNavMeshCliff);
                break;
            } else if ((checkDir == EAST || checkDir == SOUTH) && fabs(cliffDeltaZ) < kNavStepHeight) {
                if (CheckCliff(&trace.m_vEndPos, checkDir, false)) {
                    node->SetAttributes(kNavMeshCliff);
                    break;
                }
            }
        }
    }

    return node;
}

// server.dll:0xa0d6d0 (550 B, 3 chunks); guess: name
void SubdivideAreaX(CNavArea* pArea, CNavMesh* pMesh) {
    while (pArea->GetMaxVertexDistance() / NavPoly_GetMinVertexDistance(pArea) >= 4.256782531738281f) {
        float flSplitX = fabsf(NavAreaGetCorner(pArea, 0).x - NavAreaGetCorner(pArea, 2).x) * 0.5f + NavAreaGetCorner(pArea, 0).x;
        flSplitX = NavSnapToGrid(flSplitX);

        if (fabsf(flSplitX - NavAreaGetCorner(pArea, 0).x) < 0.1f)
            break;
        if (fabsf(flSplitX - NavAreaGetCorner(pArea, 2).x) < 0.1f)
            break;

        CNavArea* pFirst;
        CNavArea* pSecond;
        if (!NavMesh_SplitArea(pMesh, pArea, Vector(1.0f, 0.0f, 0.0f), flSplitX, &pFirst, &pSecond))
            break;

        SubdivideAreaX(pFirst, pMesh);
        pArea = pSecond;
    }
}

// server.dll:0xa0d900 (540 B, 3 chunks); guess: name
void SubdivideAreaY(CNavArea* pArea, CNavMesh* pMesh) {
    while (pArea->GetMaxVertexDistance() / NavPoly_GetMinVertexDistance(pArea) >= 4.256782531738281f) {
        float flSplitY = fabsf(NavAreaGetCorner(pArea, 0).y - NavAreaGetCorner(pArea, 2).y) * 0.5f + NavAreaGetCorner(pArea, 0).y;
        flSplitY = NavSnapToGrid(flSplitY);

        if (fabsf(flSplitY - NavAreaGetCorner(pArea, 0).y) < 0.1f)
            break;
        if (fabsf(flSplitY - NavAreaGetCorner(pArea, 2).y) < 0.1f)
            break;

        CNavArea* pFirst;
        CNavArea* pSecond;
        if (!NavMesh_SplitArea(pMesh, pArea, Vector(0.0f, 1.0f, 0.0f), flSplitY, &pFirst, &pSecond))
            break;

        SubdivideAreaY(pFirst, pMesh);
        pArea = pSecond;
    }
}

// server.dll:0xa0cdb0 (499 B, 3 chunks); guess: name
void CNavGenerator::AddWalkableSeedsFromRegions() {
    for (int i = 0; i < m_vecSeedRegions.Count(); ++i) {
        if ((m_vecSeedRegions[i].m_nFlags & 1u) != 0) {
            Vector vPos(
                m_vecSeedRegions[i].m_matTransform[0][3],
                m_vecSeedRegions[i].m_matTransform[1][3],
                m_vecSeedRegions[i].m_matTransform[2][3]);
            vPos.x = NavSnapToGrid(vPos.x);
            vPos.y = NavSnapToGrid(vPos.y);
            Vector vNormal;
            if (NavMesh_GetGroundHeight(m_pNavMesh, vPos, &vNormal)) {
                AddWalkableSeedSpot(vPos, vNormal);
            }
        }
    }
}

// server.dll:0xa17ca0 (446 B, 5 chunks); guess: name
void CNavGenerator::SubdivideSplitX(CNavArea* pArea, bool bSplitX, bool bSplitY, int nDepth) {
    if (!bSplitX || nDepth <= 0)
        return;

    float flHalf = fabsf(NavAreaGetCorner(pArea, 0).x - NavAreaGetCorner(pArea, 2).x) * 0.5f;
    if (flHalf < GenerationStepSize) {
        if (bSplitY) {
            SubdivideSplitY(pArea, false, bSplitY, nDepth);
        }
        return;
    }

    float flSplitX = flHalf + pArea->m_vBoundsMin.x;
    flSplitX = NavSnapToGrid(flSplitX);
    CNavArea* pFirst;
    CNavArea* pSecond;
    if (NavMesh_SplitArea(m_pNavMesh, pArea, Vector(1.0f, 0.0f, 0.0f), flSplitX, &pFirst, &pSecond)) {
        SubdivideSplitY(pFirst, bSplitX, bSplitY, nDepth);
        SubdivideSplitY(pSecond, bSplitX, bSplitY, nDepth);
    }
}

// server.dll:0xa17e60 (462 B, 3 chunks); guess: name
void CNavGenerator::SubdivideSplitY(CNavArea* pArea, bool bSplitX, bool bSplitY, int nDepth) {
    if (!bSplitY)
        return;

    float flHalf = fabsf(NavAreaGetCorner(pArea, 0).y - NavAreaGetCorner(pArea, 2).y) * 0.5f;
    if (flHalf < GenerationStepSize) {
        if (bSplitX) {
            SubdivideSplitX(pArea, bSplitX, false, nDepth - 1);
        }
        return;
    }

    float flSplitY = flHalf + pArea->m_vBoundsMin.y;
    flSplitY = NavSnapToGrid(flSplitY);
    CNavArea* pFirst;
    CNavArea* pSecond;
    if (NavMesh_SplitArea(m_pNavMesh, pArea, Vector(0.0f, 1.0f, 0.0f), flSplitY, &pFirst, &pSecond)) {
        SubdivideSplitX(pFirst, bSplitX, bSplitY, nDepth - 1);
        SubdivideSplitX(pSecond, bSplitX, bSplitY, nDepth - 1);
    }
}

// server.dll:0xa0cfb0 (516 B, 4 chunks); guess: name
void CNavGenerator::AddWalkableSeedFromPlayerStart() {
    const char* pszClass = m_pWorkBuffer ? static_cast<const char*>(m_pWorkBuffer) : "info_player_start";
    CEntityByClassnameIterator iter(nullptr, pszClass, 0, 0);
    CBaseEntity* pEntity = iter.Next();
    if (pEntity) {
        CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
        pNode->UpdateWorldSpace();
        Vector vPos = pNode->m_vecAbsOrigin;
        vPos.x = NavSnapToGrid(vPos.x);
        vPos.y = NavSnapToGrid(vPos.y);
        Vector vNormal;
        if (NavMesh_GetGroundHeight(m_pNavMesh, vPos, &vNormal)) {
            AddWalkableSeedSpot(vPos, vNormal);
        }
    }
}

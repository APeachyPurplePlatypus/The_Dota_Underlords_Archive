#pragma once
// src: public Source SDK game/server/nav_node.h (CNavNode) and nav_generate.cpp (CheckCliff, TraceAdjacentNode);
//      constructor server.dll:0xa18fa0 (0xb8 bytes), GetNode 0xa19720, CheckCrouch 0xa194b0, AddNode 0xa0fe60.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_gamemovement.h"
#include "source2/navlib_volumes.h"
#include "source2/server_navgen.h"

// src: public Source SDK game/server/nav.h
inline void AddDirectionVector(Vector* v, NavDirType dir, float amount) {
    switch (dir) {
    case NORTH:
        v->y -= amount;
        return;
    case EAST:
        v->x += amount;
        return;
    case SOUTH:
        v->y += amount;
        return;
    case WEST:
        v->x -= amount;
        return;
    default:
        return;
    }
}

// src: server.dll:0xa09710 (public Source SDK nav_generate.cpp)
bool TraceAdjacentNode(int depth, const Vector& start, const Vector& end, trace_t* trace, float zLimit);
// src: server.dll:0xa0fd10 (public Source SDK nav_generate.cpp)
bool CheckCliff(const Vector* fromPos, NavDirType dir, bool bExhaustive);

extern ConVar nav_snap_to_grid;                                   // src: str; server.dll:0x12941f0
float NavPoly_GetMinVertexDistance(const CNavPoly* pPoly);        // src: server.dll:0xbb16d0; guess: name
bool NavMesh_IsGenerating(const CNavMesh* pMesh);                 // src: server.dll:0xbaa2c0; guess: name
bool NavMesh_GetGroundHeight(CNavMesh* pMesh, const Vector& vPos, Vector* pNormal); // src: server.dll:0xba81c0; guess: name
bool NavMesh_SplitArea(CNavMesh* pMesh, CNavArea* pArea, const Vector& vNormal, float flDist, CNavArea** ppFirst, CNavArea** ppSecond); // src: server.dll:0xa08410; guess: name

// src: public Source SDK game/server/nav_area.h CNavArea::GetCorner
inline Vector NavAreaGetCorner(const CNavArea* pArea, int nCorner) {
    return pArea->m_aVerts[nCorner];
}

// src: public Source SDK game/server/nav_mesh.cpp CNavMesh::GetGridSize
inline int NavGetGridSize(bool bForceGrid = false) {
    if (bForceGrid)
        return static_cast<int>(GenerationStepSize);
    if (NavMesh_IsGenerating(g_pTheNavMesh))
        return static_cast<int>(GenerationStepSize);
    int scale = nav_snap_to_grid.GetInt();
    if (!scale)
        return 0;
    int gridSize = static_cast<int>(GenerationStepSize);
    switch (scale) {
    case 2:
        gridSize = 5;
        break;
    case 3:
        gridSize = 1;
        break;
    }
    return gridSize;
}

// src: public Source SDK game/server/nav_mesh.cpp CNavMesh::SnapToGrid
inline float NavSnapToGrid(float x, bool bForceGrid = false) {
    int gridSize = NavGetGridSize(bForceGrid);
    if (gridSize == 0)
        return x;
    float step = static_cast<float>(gridSize);
    int c = static_cast<int>(x + ((x < 0.0f) ? -0.5f : 0.5f) * step);
    c /= static_cast<int>(step);
    return static_cast<float>(c) * step;
}

// src: server.dll:0xa0d6d0 (550 B, 3 chunks), server.dll:0xa0d900 (540 B, 3 chunks); guess: names
void SubdivideAreaX(CNavArea* pArea, CNavMesh* pMesh);
void SubdivideAreaY(CNavArea* pArea, CNavMesh* pMesh);

class CNavNode {
public:
    CNavNode(const Vector& pos, const Vector& normal, CNavNode* parent); // src: server.dll:0xa18fa0
    static CNavNode* GetNode(const Vector& pos);                         // src: server.dll:0xa19720

    void ConnectTo(CNavNode* node, NavDirType dir, float obstacleHeight, float flObstacleStartDist, float flObstacleEndDist) {
        m_to[dir] = node;
        m_obstacleHeight[dir] = obstacleHeight;
        m_flObstacleStartDist[dir] = flObstacleStartDist;
        m_flObstacleEndDist[dir] = flObstacleEndDist;
    }

    Vector GetPosition() const { return m_pos; }
    void MarkAsVisited(NavDirType dir) { m_visited |= (1 << dir); }
    void SetAttributes(int bits) { m_attributeFlags |= bits; }
    void CheckCrouch(); // src: server.dll:0xa194b0

    Vector m_pos;                                 // +0x00
    Vector m_normal;                              // +0x0c
    CNavNode* m_to[NUM_DIRECTIONS];               // +0x18
    float m_obstacleHeight[NUM_DIRECTIONS];       // +0x38
    float m_flObstacleStartDist[NUM_DIRECTIONS];  // +0x48
    float m_flObstacleEndDist[NUM_DIRECTIONS];    // +0x58
    uint32_t m_id;                                // +0x68
    int m_attributeFlags;                         // +0x6c
    CNavNode* m_next;                             // +0x70
    CNavNode* m_nextAtXY;                         // +0x78
    uint8_t m_visited;                            // +0x80
    CNavNode* m_parent;                           // +0x88
    bool m_isCovered;                             // +0x90
    CNavArea* m_area;                             // +0x98
    bool m_crouch[4];                             // +0xa0
    bool m_isBlocked[4];                          // +0xa4
    float m_groundHeightAboveNode[4];             // +0xa8
};
static_assert(offsetof(CNavNode, m_id) == 0x68, "CNavNode::m_id");
static_assert(offsetof(CNavNode, m_visited) == 0x80, "CNavNode::m_visited");
static_assert(offsetof(CNavNode, m_area) == 0x98, "CNavNode::m_area");
static_assert(offsetof(CNavNode, m_crouch) == 0xa0, "CNavNode::m_crouch");
static_assert(offsetof(CNavNode, m_groundHeightAboveNode) == 0xa8, "CNavNode::m_groundHeightAboveNode");
static_assert(sizeof(CNavNode) == 0xb8, "CNavNode size");

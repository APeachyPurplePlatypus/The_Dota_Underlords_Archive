// src: RTTI (.?AVCNavDrawMesh@@ in server.dll, vtable 0xfab308 -> server.dll:0x9ec720, 613 B);
//      g_pServerDebugOverlay @ 0x12b6380; CNavMesh::m_SpatialGrid (+0xa0..+0xd0 in navlib_volumes.h).
//      guess: DrawGridCell method name (draws a spatial grid cell outline and out-of-bounds diagonal).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_nav_draw.h"
#include "source2/navlib_volumes.h"

// src: RTTI .?AVCNavDrawMesh@@ (server.dll:0x9ec720, 613 B)
class CNavDrawMesh {
public:
    virtual void DrawGridCell(const CNavMesh* pNavMesh, int nGridX, int nGridY, float flZ, float flInset, const NavDrawColor& color, bool bNoDepthTest, float flDuration);
};

static inline void DrawOverlayLine(const Vector& start, const Vector& end, const NavDrawColor& color, bool bNoDepthTest, float flDuration) {
    NavDrawColor c;
    c.r = color.r;
    c.g = color.g;
    c.b = color.b;
    c.a = color.a;
    g_pServerDebugOverlay->AddLineOverlay(start, end, c, bNoDepthTest, static_cast<double>(flDuration));
}

// server.dll:0x9ec720 (613 B)
void CNavDrawMesh::DrawGridCell(const CNavMesh* pNavMesh, int nGridX, int nGridY, float flZ, float flInset, const NavDrawColor& color, bool bNoDepthTest, float flDuration) {
    if (!g_pServerDebugOverlay) {
        return;
    }

    const float flCellSize = pNavMesh->m_SpatialGrid.m_flCellSize;
    const float flMinX = static_cast<float>(nGridX) * flCellSize + pNavMesh->m_SpatialGrid.m_flMinX;
    const float flMinY = static_cast<float>(nGridY) * flCellSize + pNavMesh->m_SpatialGrid.m_flMinY;

    Vector mins;
    mins.x = flMinX + flInset;
    mins.y = flMinY + flInset;
    mins.z = flZ;

    Vector maxs;
    maxs.x = flMinX + flCellSize - flInset;
    maxs.y = flMinY + flCellSize - flInset;
    maxs.z = flZ;

    Vector corner;
    corner.x = mins.x;
    corner.y = maxs.y;
    corner.z = flZ;

    g_pServerDebugOverlay->AddLineOverlay(mins, corner, NavDrawColor{ color.r, color.g, color.b, color.a }, bNoDepthTest, static_cast<double>(flDuration));
    g_pServerDebugOverlay->AddLineOverlay(corner, maxs, NavDrawColor{ color.r, color.g, color.b, color.a }, bNoDepthTest, static_cast<double>(flDuration));

    corner.x = maxs.x;
    corner.y = mins.y;
    corner.z = mins.z;

    g_pServerDebugOverlay->AddLineOverlay(maxs, corner, NavDrawColor{ color.r, color.g, color.b, color.a }, bNoDepthTest, static_cast<double>(flDuration));
    g_pServerDebugOverlay->AddLineOverlay(corner, mins, NavDrawColor{ color.r, color.g, color.b, color.a }, bNoDepthTest, static_cast<double>(flDuration));

    if (nGridX < 0 || nGridX >= pNavMesh->m_SpatialGrid.m_nGridSizeX || nGridY < 0 || nGridY >= pNavMesh->m_SpatialGrid.m_nGridSizeY) {
        g_pServerDebugOverlay->AddLineOverlay(mins, maxs, NavDrawColor{ color.r, color.g, color.b, color.a }, bNoDepthTest, static_cast<double>(flDuration));
    }
}

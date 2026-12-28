// src: disasm server.dll:0xa07aa0 (ComputeBestConnectingPortal, 655 B, 3 chunks);
//      callers server.dll:0x9fcd73, 0x9fce34, 0x9fcff6 (nav_edit portal selection);
//      callee CNavPoly::GetZ (server.dll:0xbb3d60); global vec3_origin (server.dll:0x12557a0).
// Reconstructed Source 2 server navlib area portal selection helper.
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

#include "source2/navlib_volumes.h"

// server.dll:0xa07aa0 (655 B, 3 chunks); guess: name (SDK CNavArea::ComputePortal across directions)
int ComputeBestConnectingPortal(const CNavArea* pFrom, const CNavArea* pTo, Vector* pOutPortal, float* pOutHalfWidth) {
    int nBestDir = -1;
    float flBestHalfWidth = 0.0f;
    Vector vBestPortal;
    vBestPortal.x = g_vNavVec3Origin.x;
    vBestPortal.y = g_vNavVec3Origin.y;
    vBestPortal.z = g_vNavVec3Origin.z;

    Vector vTo = pTo->m_center;
    Vector vFrom = pFrom->m_center;
    float dx = vTo.x - vFrom.x;
    float dy = vTo.y - vFrom.y;

    for (int dir = 0; dir < pFrom->m_nVertCount; ++dir) {
        switch (dir) {
        case NORTH:
            if (dy >= 0.0f)
                continue;
            break;
        case EAST:
            if (dx > 0.0f)
                break;
            continue;
        case SOUTH:
            if (dy <= 0.0f)
                continue;
            break;
        case WEST:
            if (dx >= 0.0f)
                continue;
            break;
        default:
            break;
        }

        Vector nw1 = pFrom->m_aVerts[0];
        Vector se1 = pFrom->m_aVerts[2];
        Vector nw2 = pTo->m_aVerts[0];
        Vector se2 = pTo->m_aVerts[2];

        float x, y, flHalfWidth;
        if (dir == NORTH || dir == SOUTH) {
            y = (dir == NORTH) ? nw1.y : se1.y;
            float left = std::max(nw1.x, nw2.x);
            float right = std::min(se1.x, se2.x);
            left = std::min(se1.x, left);
            right = std::max(nw1.x, right);
            x = (right + left) * 0.5f;
            flHalfWidth = (right - left) * 0.5f;
        } else {
            x = (dir == WEST) ? nw1.x : se1.x;
            float top = std::max(nw1.y, nw2.y);
            float bottom = std::min(se1.y, se2.y);
            top = std::min(se1.y, top);
            bottom = std::max(nw1.y, bottom);
            y = (bottom + top) * 0.5f;
            flHalfWidth = (bottom - top) * 0.5f;
        }

        float z = pFrom->GetZ(x, y);
        if (flHalfWidth > flBestHalfWidth) {
            nBestDir = dir;
            vBestPortal.x = x;
            vBestPortal.y = y;
            vBestPortal.z = z;
            flBestHalfWidth = flHalfWidth;
        }
    }

    // Store z after *pOutHalfWidth to match shipped epilogue scheduling.
    pOutPortal->x = vBestPortal.x;
    pOutPortal->y = vBestPortal.y;
    *pOutHalfWidth = flBestHalfWidth;
    pOutPortal->z = vBestPortal.z;
    return nBestDir;
}

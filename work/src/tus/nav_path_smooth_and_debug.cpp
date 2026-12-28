// src: disasm server.dll:0xa38510 (ComputePathBendingGradUniform, 657 B, 3 chunks),
//             server.dll:0xa3f6e0 (DebugDrawNavPortals, 412 B, 3 chunks).
#define GAME_DLL
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/server_nav_path_smooth.h"

// server.dll:0xa38510 (657 B, 3 chunks)
Vector ComputePathBendingGradUniform(int nCount, const Vector* pPoints, int i) {
    if (i <= 0 || i >= nCount - 1)
        return vec3_origin;

    const Vector& pPrev = pPoints[i - 1];
    const Vector& pCur = pPoints[i];
    const Vector& pNext = pPoints[i + 1];

    Vector vPrev = vec3_origin;
    Vector vNext = vec3_origin;
    if (i > 1) {
        vPrev = (pCur + pPoints[i - 2]) * -2.0f + pPrev * 4.0f;
    }

    Vector vMid = (pNext + pPrev) * 4.0f - pCur * 8.0f;

    if (i < nCount - 2) {
        vNext = (pCur + pPoints[i + 2]) * -2.0f + pNext * 4.0f;
    }

    Vector vOut = vMid + vPrev + vNext;
    return vOut;
}

// server.dll:0xa3f6e0 (412 B, 3 chunks)
void DebugDrawNavPortals(const CUtlVector<NavPortalLine_t>* pPortals, float flDuration) {
    for (const NavPortalLine_t& portal : *pPortals) {
        Vector vPerp;
        vPerp = Vector(portal.m_vStart.y - portal.m_vEnd.y, portal.m_vEnd.x - portal.m_vStart.x, 0.0f);
        vPerp.NormalizeInPlace();
        ColorRGBA_t color = COLOR_NAV_PORTAL;
        color.a = 50;
        g_pDebugOverlay->AddLineOverlayColor(portal.m_vStart, portal.m_vEnd, color, true, flDuration);

        if (portal.m_vStart.DistTo(portal.m_vEnd) < 1.0f) {
            g_pDebugOverlay->AddCircleTransformOverlay(portal.m_vStart, 5.0f, color, true, flDuration);
        }
    }
}

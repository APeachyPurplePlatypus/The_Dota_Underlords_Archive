// src: RTTI (.?AVCNavDraw@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x9e2cb0..0x9e2f09 via work/include/source2/server_nav_draw.h);
//      reads client_entities.h read-only.
// Reconstructed Source 2 server CNavDraw engine methods (4 RVAs / 538 B):
//   DrawBox (0x9e2cb0, 134 B), DrawLine (0x9e2d40, 98 B),
//   DrawSphere (0x9e2db0, 201 B), DrawAxes (0x9e2ea0, 105 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_nav_draw.h"

// server.dll:0x9e2cb0 (134 B)
void CNavDraw::DrawBox(const Vector& mins, const Vector& maxs, uint8_t r, uint8_t g, uint8_t b, uint8_t a, bool bNoDepthTest, float flDuration) {
    IServerDebugOverlay* pOverlay = g_pServerDebugOverlay;
    if (pOverlay) {
        NavDrawColor color;
        color.r = r;
        color.g = g;
        color.b = b;
        color.a = a;
        pOverlay->AddBoxOverlay(vec3_origin, mins, maxs, quat_identity, color, bNoDepthTest, static_cast<double>(flDuration));
    }
}

// server.dll:0x9e2d40 (98 B)
void CNavDraw::DrawLine(const Vector& start, const Vector& end, uint8_t r, uint8_t g, uint8_t b, uint8_t a, bool bNoDepthTest, float flDuration) {
    IServerDebugOverlay* pOverlay = g_pServerDebugOverlay;
    if (pOverlay) {
        NavDrawColor color;
        color.r = r;
        color.g = g;
        color.b = b;
        color.a = a;
        pOverlay->AddLineOverlay(start, end, color, bNoDepthTest, static_cast<double>(flDuration));
    }
}

// server.dll:0x9e2db0 (201 B)
void CNavDraw::DrawSphere(const Vector& center, float flRadius, uint8_t r, uint8_t g, uint8_t b, uint8_t a, bool bNoDepthTest, float flDuration) {
    IServerDebugOverlay* pOverlay = g_pServerDebugOverlay;
    if (pOverlay) {
        NavDrawColor color;
        color.r = r;
        color.g = g;
        color.b = b;
        color.a = a;
        NavDrawMatrix3x4 mat;
        Server_NavSetIdentityMatrix(mat);
        mat.m[0][3] = center.x;
        mat.m[1][3] = center.y;
        mat.m[2][3] = center.z;
        pOverlay->AddSphereOverlay(mat, flRadius, color, bNoDepthTest, static_cast<double>(flDuration));
    }
}

// server.dll:0x9e2ea0 (105 B)
void CNavDraw::DrawAxes(const Vector& pos, float flSize, const NavDrawColor& color, bool bNoDepthTest, double flDuration) {
    IServerDebugOverlay* pOverlay = g_pServerDebugOverlay;
    if (pOverlay) {
        pOverlay->AddAxisOverlay(pos, g_NavAxisX, g_NavAxisY, g_NavAxisZ, flSize, color, color, color, bNoDepthTest, flDuration);
    }
}

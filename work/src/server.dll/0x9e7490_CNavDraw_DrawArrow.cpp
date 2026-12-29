// src: RTTI (.?AVCNavDraw@@ in server.dll, vtable 0xfab340 slot 5 at 0x9e7490);
//      disasm (server.dll:0x9e7490..0x9e76ec, g_pServerDebugOverlay @ 0x12b6380);
//      guess: DrawArrow method name (draws a 4-line golden-ratio chevron arrowhead).
// Reconstructed Source 2 server CNavDraw::DrawArrow (server.dll:0x9e7490, 604 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/GL /Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_nav_draw.h"
#include "source2/mathlib/vector_inlines.h"

// src: guess - draws a 4-line chevron arrow at pos along dir with width flWidth (server.dll:0x9e7490, 604 B)
void CNavDraw::DrawArrow(const Vector& pos, const Vector& dir, float flWidth, const NavDrawColor& color, bool bNoDepthTest, float flDuration) {
    float flLen = flWidth * 1.618f;
    Vector vecPerp(dir.y, -dir.x, 0.0f);
    Vector vecTip = pos + dir * flLen;
    Vector vecLeft = pos - dir * flLen + vecPerp * flWidth;
    Vector vecRight = pos - dir * flLen - vecPerp * flWidth;
    Vector vecNotch = pos - dir * (flLen * 0.5f);

    g_pServerDebugOverlay->AddLineOverlay(vecTip, vecLeft, color, bNoDepthTest, static_cast<double>(flDuration));
    g_pServerDebugOverlay->AddLineOverlay(vecTip, vecRight, color, bNoDepthTest, static_cast<double>(flDuration));
    g_pServerDebugOverlay->AddLineOverlay(vecLeft, vecNotch, color, bNoDepthTest, static_cast<double>(flDuration));
    g_pServerDebugOverlay->AddLineOverlay(vecRight, vecNotch, color, bNoDepthTest, static_cast<double>(flDuration));
}

// src: RTTI (.?AVCNavDraw@@ in server.dll, vtable 0xfab340 slot 4 at 0x9e70b0);
//      disasm (server.dll:0x9e70b0..0x9e7487, g_pServerDebugOverlay @ 0x12b6380,
//              g_NavAxisY @ 0x1134cc0, g_NavAxisZ @ 0x1134cd0);
//      guess: DrawArc method name (draws a circular arc around center in plane normal in 10-degree segments).
// Reconstructed Source 2 server CNavDraw::DrawArc (server.dll:0x9e70b0, 983 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>
#include "source2/server_nav_draw.h"
#include "source2/mathlib/vector_inlines.h"

// src: guess - draws a circular arc around center with plane normal in 10-degree line segments (server.dll:0x9e70b0, 983 B)
void CNavDraw::DrawArc(const Vector& center, const Vector& normal, float flRadius, float flStartAngle, float flEndAngle, const NavDrawColor& color, bool bNoDepthTest, float flDuration) {
    const float flDegToRad = 3.14159265358979323846f / 180.0f;
    float flStartRad = flStartAngle * flDegToRad;
    float flArcRad = AngleNormalizePositive(flEndAngle - flStartAngle) * flDegToRad;
    if (flArcRad == 0.0f) {
        flArcRad = 360.0f;
    }

    Vector vSide = (DotProduct(normal, g_NavAxisZ) < 0.9f) ? normal.Cross(g_NavAxisZ) : normal.Cross(g_NavAxisY);
    vSide.NormalizeInPlace();
    Vector vUp = normal.Cross(vSide);

    const float flStep = static_cast<float>(10.0 * (3.14159265358979323846 / 180.0));
    for (float flAngle = 0.0f; flAngle < flArcRad; flAngle += flStep) {
        float flNextAngle = flAngle + flStep;
        if (flNextAngle > flArcRad) {
            flNextAngle = flArcRad;
        }

        float flA0 = flStartRad + flAngle;
        float flA1 = flStartRad + flNextAngle;

        float flCos0 = cosf(flA0) * flRadius;
        float flSin0 = sinf(flA0) * flRadius;
        float flCos1 = cosf(flA1) * flRadius;
        float flSin1 = sinf(flA1) * flRadius;

        Vector vStart = center + vSide * flCos0 + vUp * flSin0;
        Vector vEnd = center + vSide * flCos1 + vUp * flSin1;

        g_pServerDebugOverlay->AddLineOverlay(vStart, vEnd, color, bNoDepthTest, static_cast<double>(flDuration));
    }
}

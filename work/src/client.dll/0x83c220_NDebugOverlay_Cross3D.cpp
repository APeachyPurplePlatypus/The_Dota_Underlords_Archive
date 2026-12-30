// src: client.dll:0x83c220 (431 B, 3 chunks: 0x83c220, 0x83c257, 0x83c38b);
//      public Source SDK game/shared/debugoverlay_shared.cpp NDebugOverlay::Cross3D.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "source2/client_entities.h"
#include "source2/debug_visualizer.h"
#include "source2/interfaces/idebugoverlay.h"
#include "source2/mathlib/vector_inlines.h"

namespace NDebugOverlay {

inline void Line(const Vector& origin, const Vector& target, int r, int g, int b, bool noDepthTest, float duration) {
    if (g_pDebugOverlay)
        g_pDebugOverlay->AddLineOverlayRGB(origin, target, r, g, b, noDepthTest, duration);
}

// client.dll:0x83c220 (431 B, 3 chunks: 0x83c220, 0x83c257, 0x83c38b)
// Note: shipped client.dll:0x83c220 LTCG-propagates r=255 and noDepthTest=true from both callers (0x25e441, 0x6c255c).
void Cross3D(const Vector& position, float size, int /*r*/, int g, int b, bool /*noDepthTest*/, float flDuration) {
    Line(position + Vector(size, 0, 0), position - Vector(size, 0, 0), 255, g, b, true, flDuration);
    Line(position + Vector(0, size, 0), position - Vector(0, size, 0), 255, g, b, true, flDuration);
    Line(position + Vector(0, 0, size), position - Vector(0, 0, size), 255, g, b, true, flDuration);
}

} // namespace NDebugOverlay

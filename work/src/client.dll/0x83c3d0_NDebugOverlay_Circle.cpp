// src: public Source SDK game/shared/debugoverlay_shared.cpp NDebugOverlay::Circle (the form with two axes).
#include "../../include/source2/client_entities.h"
#include "../../include/source2/debug_visualizer.h"
#include "../../include/source2/interfaces/idebugoverlay.h"
#include "../../include/source2/mathlib/vector_inlines.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern "C" __declspec(dllimport) void V_sincosf(float x, float* s, float* c); // src: imp:tier0.dll!V_sincosf

namespace NDebugOverlay {

inline void Line(const Vector& origin, const Vector& target, int r, int g, int b, bool noDepthTest, float duration) {
    if (g_pDebugOverlay)
        g_pDebugOverlay->AddLineOverlayRGB(origin, target, r, g, b, noDepthTest, duration);
}

inline void Triangle(const Vector& p1, const Vector& p2, const Vector& p3, int r, int g, int b, int a, bool noDepthTest, float duration) {
    g_pDebugOverlay->AddTriangleOverlayRGB(p1, p2, p3, r, g, b, a, noDepthTest, duration);
}

// client.dll:0x83c3d0 (517 B)
void Circle(const Vector& position, const Vector& xAxis, const Vector& yAxis, float radius, int r, int g, int b, int a,
            bool bNoDepthTest, float flDuration) {
    const unsigned int nSegments = 16;
    const float flRadStep = (M_PI * 2.0f) / (float)nSegments;

    Vector vecLastPosition;

    // the first position is kept for the triangle fan
    Vector vecStart = position + xAxis * radius;
    Vector vecPosition = vecStart;

    for (int i = 1; i <= nSegments; i++) {
        vecLastPosition = vecPosition;

        float flSin, flCos;
        V_sincosf(flRadStep * i, &flSin, &flCos);
        vecPosition = position + (xAxis * flCos * radius) + (yAxis * flSin * radius);

        Line(vecLastPosition, vecPosition, r, g, b, bNoDepthTest, flDuration);

        if (a && i > 1)
            Triangle(vecStart, vecLastPosition, vecPosition, r, g, b, a, bNoDepthTest, flDuration);
    }
}

}

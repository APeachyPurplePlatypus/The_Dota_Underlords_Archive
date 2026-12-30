#pragma once
// src: public Source SDK game/server/nav_colors.h, game/server/nav_colors.cpp, game/server/ndebugoverlay.h;
//      disasm server.dll:0x9e62f0 (NavDrawTriangle, 558 B), 0xbbc6e0 (GetNavEditColor);
//      reads canonical source2/mathlib/vector_inlines.h and source2/interfaces/idebugoverlay.h.

#include <stdint.h>

#include "source2/interfaces/idebugoverlay.h"
#include "source2/mathlib/vector_inlines.h"

// public Source SDK game/server/nav_colors.h
enum NavEditColor {
    NavNormalColor = 0,
};

// src: server.dll:0x9e6388, 0xbbc6e0 (4-byte packed RGBA returned via hidden sret and unpacked by shifts)
struct NavEditColorRGBA_t {
    NavEditColorRGBA_t() {}
    uint32_t m_rgba;

    int r() const { return static_cast<uint8_t>(m_rgba); }
    int g() const { return static_cast<uint8_t>(m_rgba >> 8); }
    int b() const { return static_cast<uint8_t>(m_rgba >> 16); }
};
static_assert(sizeof(NavEditColorRGBA_t) == 4, "NavEditColorRGBA_t size");

NavEditColorRGBA_t GetNavEditColor(NavEditColor color); // src: server.dll:0xbbc6e0

// public Source SDK game/server/ndebugoverlay.cpp
namespace NDebugOverlay {
inline void Line(const Vector& origin, const Vector& target, int r, int g, int b, bool noDepthTest, float flDuration) {
    if (g_pDebugOverlay) {
        g_pDebugOverlay->AddLineOverlayRGB(origin, target, r, g, b, noDepthTest, flDuration);
    }
}
inline void Triangle(const Vector& p1, const Vector& p2, const Vector& p3, int r, int g, int b, int a, bool noDepthTest, float flDuration) {
    if (g_pDebugOverlay) {
        g_pDebugOverlay->AddTriangleOverlayRGB(p1, p2, p3, r, g, b, a, noDepthTest, flDuration);
    }
}
// src: public Source SDK game/server/ndebugoverlay.cpp, server.dll:0x814c60 (442 B)
void Cross3D(const Vector& position, float size, int r, int g, int b, bool noDepthTest, float flDuration);
// src: public Source SDK game/server/ndebugoverlay.cpp, server.dll:0x814e20 (1354 B)
void VertArrow(const Vector& startPos, const Vector& endPos, float width, int r, int g, int b, int a, bool noDepthTest, float flDuration);
// src: server.dll:0x815370 (1405 B); generalized HorzArrow/VertArrow overlay taking an explicit up axis; guess: name
void Arrow(const Vector& startPos, const Vector& endPos, const Vector& up, float width, int r, int g, int b, int a, bool noDepthTest, float flDuration);
// src: public Source SDK game/shared/debugoverlay_shared.cpp, server.dll:0x815ea0 (517 B) / client.dll:0x83c3d0
void Circle(const Vector& position, const Vector& xAxis, const Vector& yAxis, float radius, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
// src: public Source SDK game/shared/debugoverlay_shared.cpp, server.dll:0x8160b0 (333 B)
void Sphere(const Vector& vCenter, const QAngle& angles, float flRadius, int r, int g, int b, int a, bool bNoDepthTest, float flDuration);
} // namespace NDebugOverlay

// public Source SDK game/server/nav_colors.cpp
inline void NavDrawLine(const Vector& from, const Vector& to, NavEditColor color) {
    const Vector offset(0.0f, 0.0f, 1.0f);
    NavEditColorRGBA_t clr = GetNavEditColor(color);
    NDebugOverlay::Line(from + offset, to + offset, clr.r(), clr.g(), clr.b(), false, 0.15f);
}

void NavDrawTriangle(const Vector& point1, const Vector& point2, const Vector& point3, NavEditColor color); // src: server.dll:0x9e62f0 (558 B)

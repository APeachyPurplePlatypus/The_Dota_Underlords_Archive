#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
// src: public Source SDK game/server/nav_colors.cpp NavDrawTriangle;
//      disasm server.dll:0x9e62f0 (558 B); 0xbbc6e0 (GetNavEditColor); g_pDebugOverlay @ 0x12b6380.
#include "source2/server_nav_colors.h"

// server.dll:0x9e62f0 (558 B)
void NavDrawTriangle(const Vector& point1, const Vector& point2, const Vector& point3, NavEditColor color) {
    NavDrawLine(point1, point2, color);
    NavDrawLine(point2, point3, color);
    NavDrawLine(point1, point3, color);
}

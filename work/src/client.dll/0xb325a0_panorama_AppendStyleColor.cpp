// src: str "transparent", "#%02X%02X%02X%02X" (client.dll:0xb325a0), "color-stop( %s, ", " )" (client.dll:0xb33060)
// guess: colour and gradient colour-stop style text helpers (names unknown). One translation unit: the colour
// helper is inlined into the colour-stop helper, which the fill-brush helper (client.dll:0xb32640) calls per stop.
// The colour is the tier0 Color class (four bytes compared as one int against a Color(0,0,0,0) temporary);
// w162_panorama_border.h declares the colour helper with the frozen CStyleColor type for its callers.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w168_style_format.h"

namespace panorama {

// guess: one gradient stop (position in percent, colour); 8-byte elements of the gradient stop vectors.
struct ColorStop_t {
    float m_flPercent; // +0x00
    Color m_color;     // +0x04
};
static_assert(sizeof(ColorStop_t) == 0x08, "ColorStop_t size");

void FUN_00b325a0(CFmtStr1024* pOut, Color color) {
    if (color == Color(0, 0, 0, 0)) {
        pOut->Append("transparent");
        return;
    }
    pOut->AppendFormat("#%02X%02X%02X%02X", color.r(), color.g(), color.b(), color.a());
}

void FUN_00b33060(CFmtStr1024* pOut, const ColorStop_t& stop) {
    pOut->AppendFormat("color-stop( %s, ", FUN_b3d570(stop.m_flPercent));
    FUN_00b325a0(pOut, stop.m_color);
    pOut->Append(" )");
}

} // namespace panorama

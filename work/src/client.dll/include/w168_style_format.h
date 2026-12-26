#pragma once
// src: panorama style value -> text helpers in client.dll (0xb324e0..0xb33800, 0xb3d570), all writing into the
//      tier1 CFmtStrN<1024> style buffer of w162_fmtstr.h (inline Append, out-of-line AppendFormat 0xa9ddd0).
//      str "%f" @ 0xd78ad0, "." @ 0xe94284 (float trimming), imp:tier0.dll!V_snprintf.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "w162_fmtstr.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int maxLen, const char* pFormat, ...); // imp:tier0.dll!V_snprintf

// src: public/Color.h (tier0 Color: four bytes compared as one int; "#%02X%02X%02X%02X" prints r, g, b, a).
class Color {
public:
    Color() { SetRawColor(0); }
    Color(int _r, int _g, int _b, int _a) { SetColor(_r, _g, _b, _a); }

    void SetColor(int _r, int _g, int _b, int _a = 0) {
        _color[0] = (unsigned char)_r;
        _color[1] = (unsigned char)_g;
        _color[2] = (unsigned char)_b;
        _color[3] = (unsigned char)_a;
    }
    void SetRawColor(int color32) { memcpy(_color, &color32, sizeof(color32)); }
    int GetRawColor() const {
        int color32;
        memcpy(&color32, _color, sizeof(color32));
        return color32;
    }

    int r() const { return _color[0]; }
    int g() const { return _color[1]; }
    int b() const { return _color[2]; }
    int a() const { return _color[3]; }

    bool operator==(const Color& rhs) const { return GetRawColor() == rhs.GetRawColor(); }
    bool operator!=(const Color& rhs) const { return !(operator==(rhs)); }

private:
    unsigned char _color[4];
};
static_assert(sizeof(Color) == 4, "Color size");

namespace panorama {

// Float -> shortest decimal text in a static buffer: "%f", then the run of zeros at the end of the fraction is cut
// back to a single zero (name unknown; out-of-line copy client.dll:0xb3d570, inlined by the style formatters).
inline const char* FUN_b3d570(float flValue) {
    static char s_szValue[32];
    V_snprintf(s_szValue, sizeof(s_szValue), "%f", flValue);
    char* pDot = strstr(s_szValue, ".");
    if (pDot) {
        while (*pDot) {
            while (*pDot && *pDot != '0')
                ++pDot;
            char* pZeros = pDot;
            while (*pDot && *pDot == '0')
                ++pDot;
            if (!*pDot)
                pZeros[1] = '\0';
        }
    }
    return s_szValue;
}

} // namespace panorama

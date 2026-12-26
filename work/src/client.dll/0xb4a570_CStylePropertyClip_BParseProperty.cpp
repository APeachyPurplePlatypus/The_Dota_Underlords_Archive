// src: RTTI (.?AVCStylePropertyClip@panorama@@, client.dll:0xb4a570, 265 B);
//      str "none" @ 0xd1bf00; imp (tier0.dll!_V_strnicmp_fast);
//      uses shared source2/panorama_style_border.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"

extern "C" {
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: tier0.dll!_V_strnicmp_fast
}

namespace panorama {

extern bool BParseClipRect(CStyleLength* pRight, CStyleLength* pBottom, CStyleLength* pLeft, CStyleLength* pTop, const char* pszText, const char** ppEnd, float flDefault); // src: client.dll:0xb3aa40
extern bool BParseClipRadial(CStyleLength* pX, CStyleLength* pY, float* pflStart, float* pflSweep, const char* pszText, const char** ppEnd); // src: client.dll:0xb3a620

class CStylePropertyClip : public CStyleProperty {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // src: guess - parses clip rect/radial properties (client.dll:0xb4a570, 265 B)

    bool m_bHasRect;             // +0x10
    CStyleLength m_RectTop;      // +0x14
    CStyleLength m_RectRight;    // +0x1c
    CStyleLength m_RectBottom;   // +0x24
    CStyleLength m_RectLeft;     // +0x2c
    bool m_bHasRadial;           // +0x34
    CStyleLength m_RadialX;      // +0x38
    CStyleLength m_RadialY;      // +0x40
    float m_flRadialStartAngle;  // +0x48
    float m_flRadialSweepAngle;  // +0x4c
};
static_assert(offsetof(CStylePropertyClip, m_bHasRect) == 0x10, "CStylePropertyClip::m_bHasRect");
static_assert(offsetof(CStylePropertyClip, m_RectTop) == 0x14, "CStylePropertyClip::m_RectTop");
static_assert(offsetof(CStylePropertyClip, m_RectRight) == 0x1c, "CStylePropertyClip::m_RectRight");
static_assert(offsetof(CStylePropertyClip, m_RectBottom) == 0x24, "CStylePropertyClip::m_RectBottom");
static_assert(offsetof(CStylePropertyClip, m_RectLeft) == 0x2c, "CStylePropertyClip::m_RectLeft");
static_assert(offsetof(CStylePropertyClip, m_bHasRadial) == 0x34, "CStylePropertyClip::m_bHasRadial");
static_assert(offsetof(CStylePropertyClip, m_RadialX) == 0x38, "CStylePropertyClip::m_RadialX");
static_assert(offsetof(CStylePropertyClip, m_RadialY) == 0x40, "CStylePropertyClip::m_RadialY");
static_assert(offsetof(CStylePropertyClip, m_flRadialStartAngle) == 0x48, "CStylePropertyClip::m_flRadialStartAngle");
static_assert(offsetof(CStylePropertyClip, m_flRadialSweepAngle) == 0x4c, "CStylePropertyClip::m_flRadialSweepAngle");

// client.dll:0xb4a570 (265 B)
bool CStylePropertyClip::BParseProperty(const CStyleSymbol& sym, const char* pszValue) {
    (void)sym;
    if (!_V_strnicmp_fast(pszValue, "none", 4)) {
        return true;
    }

    bool bParsed = false;
    while (true) {
        if (BParseClipRect(&m_RectRight, &m_RectBottom, &m_RectLeft, &m_RectTop, pszValue, &pszValue, 1.0f)) {
            m_bHasRect = true;
            bParsed = true;
        } else if (BParseClipRadial(&m_RadialX, &m_RadialY, &m_flRadialStartAngle, &m_flRadialSweepAngle, pszValue, &pszValue)) {
            m_bHasRadial = true;
            bParsed = true;
        } else {
            break;
        }
    }
    return bParsed;
}

} // namespace panorama

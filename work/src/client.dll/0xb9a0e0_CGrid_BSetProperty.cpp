// src: RTTI (.?AVCGrid@panorama@@, client.dll:0xb9a0e0, 882 B);
//      str "scrolldirection", "verticalcount", "horizontalcount", "scaleoffset", "movementwrap", "focusmargin",
//      "vertical", "left", "right", "up", "down"; imp:tier0.dll!V_stricmp_fast, V_atoi, V_atof.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast /Iwork/include.

#include "source2/panorama_panel2d.h"

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
__declspec(dllimport) int V_atoi(const char* str);                        // src: imp:tier0.dll!V_atoi
__declspec(dllimport) double V_atof(const char* str);                     // src: imp:tier0.dll!V_atof
}

namespace panorama {

// client.dll:0xb9a0e0 (882 B)
bool CGrid::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symScrollDirection("scrolldirection");
    static CPanoramaSymbol s_symVerticalCount("verticalcount");
    static CPanoramaSymbol s_symHorizontalCount("horizontalcount");
    static CPanoramaSymbol s_symScaleOffset("scaleoffset");
    static CPanoramaSymbol s_symMovementWrap("movementwrap");
    static CPanoramaSymbol s_symFocusMargin("focusmargin");

    if (symName == s_symScrollDirection) {
        m_nItemCount = 0;
        SetScrollDirection(V_stricmp_fast(pchValue, "vertical") == 0 ? 1 : 0);
        return true;
    } else if (symName == s_symVerticalCount) {
        m_nMaxVisibleCols = V_atoi(pchValue);
        return true;
    } else if (symName == s_symHorizontalCount) {
        m_nMaxVisibleRows = V_atoi(pchValue);
        return true;
    } else if (symName == s_symScaleOffset) {
        m_flScrollScale = static_cast<float>(V_atof(pchValue));
        return true;
    } else if (symName == s_symFocusMargin) {
        m_nVisibleMargin = V_atoi(pchValue);
        m_pPanel->InvalidateSizeAndPosition();
        return true;
    } else if (symName == s_symMovementWrap) {
        if (V_stricmp_fast(pchValue, "left") == 0) {
            m_eWrapDirection = k_eGridMove_Left;
        } else if (V_stricmp_fast(pchValue, "right") == 0) {
            m_eWrapDirection = k_eGridMove_Right;
        } else if (V_stricmp_fast(pchValue, "up") == 0) {
            m_eWrapDirection = k_eGridMove_Up;
        } else if (V_stricmp_fast(pchValue, "down") == 0) {
            m_eWrapDirection = k_eGridMove_Down;
        } else {
            m_eWrapDirection = k_eGridMove_None;
        }
        return true;
    }

    return CPanel2D::BSetProperty(symName, pchValue);
}

} // namespace panorama

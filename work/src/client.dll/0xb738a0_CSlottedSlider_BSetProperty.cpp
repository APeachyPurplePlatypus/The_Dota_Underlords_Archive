// src: RTTI (.?AVCSlottedSlider@panorama@@, vtable client.dll:0xcd2ca0;
//      .?AVCSlider@panorama@@, vtable client.dll:0xcd29f0);
//      str "notches", "SliderNotch", "direction", "vertical", "horizontal", "Horizontal".
// Reconstructed panorama::CSlottedSlider::BSetProperty (client.dll:0xb738a0, 917 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast /Iwork/include).

#include <stdlib.h>

#include "source2/panorama/slider.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

namespace panorama {

// src: client.dll:0xb73780 (285 B) — also defined in slider.cpp so CSlottedSlider::BSetProperty inlines it.
bool CSlider::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symDirection("direction");
    if (symName == s_symDirection) {
        if (V_stricmp_fast(pchValue, "vertical") == 0) {
            SetDirection(0);
            return true;
        }
        if (V_stricmp_fast(pchValue, "horizontal") == 0) {
            SetDirection(1);
            return true;
        }
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}

// src: client.dll:0xb738a0 (917 B)
bool CSlottedSlider::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symNotches("notches");
    static CPanoramaSymbol s_symSliderNotch("SliderNotch");
    if (symName == s_symNotches) {
        m_vecNotchPanels.PurgeAndDeleteElements();
        int nNotches = atoi(pchValue);
        m_nNumNotches = nNotches;
        m_flIncrement = 1.0f / static_cast<float>(nNotches - 1);
        for (int i = 0; i < nNotches; ++i) {
            CPanel2D* pNotch = new CPanel2D(this, "");
            pNotch->AddClass("SliderNotch");
            m_vecNotchPanels.AddToTail(pNotch);
        }
        return true;
    }
    return CSlider::BSetProperty(symName, pchValue);
}

} // namespace panorama

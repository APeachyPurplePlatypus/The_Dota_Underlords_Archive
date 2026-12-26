// src: RTTI (.?AVCProgressBar@panorama@@ in client.dll); str "min", "max", "value", "vertical"; imp:tier0.dll!V_atof
// panorama::CProgressBar::BSetProperty (client.dll 0xba2040, 638 B): the four progress-bar layout properties, each
// invalidating the panel when the value changes; everything else goes to CPanel2D::BSetProperty.
// Recipe: panorama area, 14.29 --profile valve -- /Ob3 /fp:fast.
#include "source2/panorama_panel2d.h"

extern "C" __declspec(dllimport) double V_atof(const char* str); // imp:tier0.dll!V_atof

namespace panorama {

// client.dll:0xba2040 (638 B)
bool CProgressBar::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symMin("min");
    static CPanoramaSymbol s_symMax("max");
    static CPanoramaSymbol s_symValue("value");
    static CPanoramaSymbol s_symVertical("vertical");
    if (symName == s_symMin) {
        float flMin = (float)V_atof(pchValue);
        if (flMin != m_flMin) {
            m_flMin = flMin;
            m_pPanel->InvalidateSizeAndPosition(); // IUIPanel slot 80
        }
        return true;
    }
    if (symName == s_symMax) {
        float flMax = (float)V_atof(pchValue);
        if (flMax != m_flMax) {
            m_flMax = flMax;
            m_pPanel->InvalidateSizeAndPosition();
        }
        return true;
    }
    if (symName == s_symValue) {
        float flValue = (float)V_atof(pchValue);
        if (flValue != m_flValue) {
            m_flValue = flValue;
            m_pPanel->InvalidateSizeAndPosition();
        }
        return true;
    }
    if (symName == s_symVertical) {
        bool bVertical = false;
        if (FUN_b3bdc0(pchValue, &bVertical)) {
            if (m_bVertical != bVertical) {
                m_bVertical = bVertical;
                m_pPanel->InvalidateSizeAndPosition();
            }
            return true;
        }
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}

} // namespace panorama

// src: RTTI .?AVCDAC_UI_SwipePanel@@, CPanel2D::BSetProperty override
// client.dll:0x21a8b0 (566 B). Unrecognized properties are accepted without changing the panel.
#include "source2/client_dac_ui_swipe_panel.h"

extern "C" __declspec(dllimport) int V_atoi(const char* str); // src: imp:tier0.dll!V_atoi
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* a, const char* b); // src: imp:tier0.dll!V_stricmp_fast

bool CDAC_UI_SwipePanel::BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) {
    static const panorama::CPanoramaSymbol s_symDirection("direction");
    static const panorama::CPanoramaSymbol s_symThreshold("threshold");
    static const panorama::CPanoramaSymbol s_symSize("size");
    static const panorama::CPanoramaSymbol s_symPanels("panels");
    static const panorama::CPanoramaSymbol s_symLoop("loop");

    if (symName == s_symDirection) {
        if (V_stricmp_fast(pchValue, "vertical") == 0)
            m_direction = Vertical;
        else if (V_stricmp_fast(pchValue, "horizontal") == 0)
            m_direction = Horizontal;
    } else if (symName == s_symThreshold) {
        m_nThreshold = V_atoi(pchValue);
    } else if (symName == s_symSize) {
        m_nPageSize = V_atoi(pchValue);
    } else if (symName == s_symPanels) {
        m_nPageCount = V_atoi(pchValue);
    } else if (symName == s_symLoop) {
        m_bWrap = V_stricmp_fast(pchValue, "true") == 0;
    }
    return true;
}

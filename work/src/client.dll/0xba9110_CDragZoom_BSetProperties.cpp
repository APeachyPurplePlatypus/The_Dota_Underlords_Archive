// src: RTTI (.?AVCDragZoom@panorama@@ in client.dll, slot 25 of vtable);
//      str "extrazoomout", "startzoomed", "mousewheeltickcount", "maxscale",
//          "invertminscalecalc", "disabledoubleclick", "strictclamptranslation",
//          "multitouchzoomscale"; imp:tier0.dll!V_atof, Plat_IsHighDPI
// panorama::CDragZoom::BSetProperties (client.dll 0xba9110, 1069 B):
// Parses drag-zoom layout properties from the property vector, adjusts multitouch zoom
// scale for HighDPI, and delegates to CPanel2D::BSetProperties.
#include <stdlib.h>
#include "source2/panorama/panel2d.h"

extern "C" __declspec(dllimport) double V_atof(const char* str); // imp:tier0.dll!V_atof
extern "C" __declspec(dllimport) bool Plat_IsHighDPI();          // imp:tier0.dll!Plat_IsHighDPI

namespace panorama {

class CDragZoom : public CPanel2D {
public:
    bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override; // src: client.dll:0xba9110

    uint64_t m_nUnk20;              // +0x20 guess: name
    float m_flPanX;                 // +0x28 guess: name
    float m_flPanY;                 // +0x2c guess: name
    bool m_bFitToWindow;            // +0x30 guess: name ("startzoomed")
    float m_flZoom;                 // +0x34 guess: name
    int32_t m_nMouseWheelTickCount; // +0x38 guess: name ("mousewheeltickcount")
    uint32_t m_nUnk3c;              // +0x3c guess: name
    CPanel2D* m_pContent;           // +0x40 guess: name
    uint32_t m_nUnk48;              // +0x48 guess: name
    float m_flScaledHeight;         // +0x4c guess: name
    float m_flScaledWidth;          // +0x50 guess: name
    float m_flActualHeight;         // +0x54 guess: name
    float m_flActualWidth;          // +0x58 guess: name
    float m_flMinZoom;              // +0x5c guess: name
    float m_flMaxScale;             // +0x60 guess: name ("maxscale")
    bool m_bResetPending;           // +0x64 guess: name
    float m_flExtraZoomOut;         // +0x68 guess: name ("extrazoomout")
    float m_flMultitouchZoomScale;  // +0x6c guess: name ("multitouchzoomscale")
    uint32_t m_nUnk70;              // +0x70 guess: name
    uint32_t m_nUnk74;              // +0x74 guess: name
    uint32_t m_nUnk78;              // +0x78 guess: name
    bool m_bInvertMinScaleCalc;     // +0x7c guess: name ("invertminscalecalc")
    bool m_bDisableDoubleClick;     // +0x7d guess: name ("disabledoubleclick")
    bool m_bStrictClampTranslation; // +0x7e guess: name ("strictclamptranslation")
};

static_assert(offsetof(CDragZoom, m_bFitToWindow) == 0x30, "CDragZoom::m_bFitToWindow");
static_assert(offsetof(CDragZoom, m_nMouseWheelTickCount) == 0x38, "CDragZoom::m_nMouseWheelTickCount");
static_assert(offsetof(CDragZoom, m_flMaxScale) == 0x60, "CDragZoom::m_flMaxScale");
static_assert(offsetof(CDragZoom, m_flExtraZoomOut) == 0x68, "CDragZoom::m_flExtraZoomOut");
static_assert(offsetof(CDragZoom, m_flMultitouchZoomScale) == 0x6c, "CDragZoom::m_flMultitouchZoomScale");
static_assert(offsetof(CDragZoom, m_bInvertMinScaleCalc) == 0x7c, "CDragZoom::m_bInvertMinScaleCalc");
static_assert(offsetof(CDragZoom, m_bStrictClampTranslation) == 0x7e, "CDragZoom::m_bStrictClampTranslation");

bool CDragZoom::BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) {
    static CPanoramaSymbol s_symExtraZoomOut("extrazoomout");
    static CPanoramaSymbol s_symStartZoomed("startzoomed");
    static CPanoramaSymbol s_symMouseWheelTickCount("mousewheeltickcount");
    static CPanoramaSymbol s_symMaxScale("maxscale");
    static CPanoramaSymbol s_symInvertMinScaleCalc("invertminscalecalc");
    static CPanoramaSymbol s_symDisableDoubleClick("disabledoubleclick");
    static CPanoramaSymbol s_symStrictClampTranslation("strictclamptranslation");
    static CPanoramaSymbol s_symMultitouchZoomScale("multitouchzoomscale");

    m_flMultitouchZoomScale = 5.0f;
    if (Plat_IsHighDPI()) {
        m_flMultitouchZoomScale *= 0.5f;
    }

    bool bRet = true;
    for (int i = 0; i < vecProperties.Count(); ++i) {
        const ParsedPanelProperty_t& prop = vecProperties[i];
        if (prop.m_Name == s_symExtraZoomOut) {
            m_flExtraZoomOut = (float)V_atof(prop.m_pchValue);
        } else if (prop.m_Name == s_symStartZoomed) {
            m_bFitToWindow = (atoi(prop.m_pchValue) == 0);
        } else if (prop.m_Name == s_symMouseWheelTickCount) {
            m_nMouseWheelTickCount = atoi(prop.m_pchValue);
            if (m_nMouseWheelTickCount == 0) {
                m_nMouseWheelTickCount = 1;
            }
        } else if (prop.m_Name == s_symMaxScale) {
            m_flMaxScale = (float)V_atof(prop.m_pchValue);
        } else if (prop.m_Name == s_symInvertMinScaleCalc) {
            m_bInvertMinScaleCalc = (atoi(prop.m_pchValue) > 0);
        } else if (prop.m_Name == s_symDisableDoubleClick) {
            m_bDisableDoubleClick = (atoi(prop.m_pchValue) > 0);
        } else if (prop.m_Name == s_symStrictClampTranslation) {
            m_bStrictClampTranslation = (atoi(prop.m_pchValue) > 0);
        } else if (prop.m_Name == s_symMultitouchZoomScale) {
            m_flMultitouchZoomScale *= (float)V_atof(prop.m_pchValue);
        }
    }

    if (!CPanel2D::BSetProperties(vecProperties)) {
        bRet = false;
    }
    return bRet;
}

} // namespace panorama

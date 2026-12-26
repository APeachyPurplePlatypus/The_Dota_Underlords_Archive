// src: RTTI (.?AVCGrid@panorama@@, vtable client.dll:0xcd87a0 slot 69); str "scrolldirection", "verticalcount" ...
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/panorama/debug_property_output.h"
#include "../../include/source2/tier1/numstr.h"

namespace panorama {

// client.dll:0xb9bef0
void CGrid::GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) {
    static CPanoramaSymbol symScrollDirection("scrolldirection");
    static CPanoramaSymbol symVerticalCount("verticalcount");
    static CPanoramaSymbol symHorizontalCount("horizontalcount");
    static CPanoramaSymbol symScaleOffset("scaleoffset");
    static CPanoramaSymbol symMovementWrap("movementwrap");
    static CPanoramaSymbol symFocusMargin("focusmargin");

    CPanel2D::GetDebugPropertyInfo(pvecProperties);

    pvecProperties->AddToTail(new DebugPropertyOutput_t(symScrollDirection.String(), m_nScrollAxis == 1 ? "vertical" : "horizontal"));
    pvecProperties->AddToTail(new DebugPropertyOutput_t(symVerticalCount.String(), CNumStr(m_nMaxVisibleCols)));
    pvecProperties->AddToTail(new DebugPropertyOutput_t(symHorizontalCount.String(), CNumStr(m_nMaxVisibleRows)));
    if (m_flScrollScale != 1.0f)
        pvecProperties->AddToTail(new DebugPropertyOutput_t(symScaleOffset.String(), CNumStr(m_flScrollScale)));
    if (m_nVisibleMargin != 0)
        pvecProperties->AddToTail(new DebugPropertyOutput_t(symFocusMargin.String(), CNumStr(m_nVisibleMargin)));

    if (m_eWrapDirection != k_eGridMove_None) {
        const char* pchWrap = "none";
        switch (m_eWrapDirection) {
        case k_eGridMove_Up:
            pchWrap = "up";
            break;
        case k_eGridMove_Down:
            pchWrap = "down";
            break;
        case k_eGridMove_Left:
            pchWrap = "left";
            break;
        case k_eGridMove_Right:
            pchWrap = "right";
            break;
        }
        pvecProperties->AddToTail(new DebugPropertyOutput_t(symMovementWrap.String(), pchWrap));
    }
}

} // namespace panorama

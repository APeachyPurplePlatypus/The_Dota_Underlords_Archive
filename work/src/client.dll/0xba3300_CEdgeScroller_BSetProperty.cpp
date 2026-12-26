// src: RTTI (.?AVCEdgeScroller@panorama@@ in client.dll, class tag of 0xba3300); str "pagescroll" @ 0xcd9818
// panorama::CEdgeScroller::BSetProperty (client.dll 0xba3300, 235 B): handles the "pagescroll" layout property,
// everything else goes to CPanel2D::BSetProperty.
// Recipe: panorama area, 14.29.30037 --profile valve -- /fp:fast (function-local static guard is the out-of-line `jg`
// form, so no /d2OptimizeMagicStatics-).
// Uses the canonical CPanel2D (work/include/source2/panorama/panel2d.h): slot 26 BSetProperty takes the symbol BY VALUE
// (the shipped call sites 0xba3389 here and 0xb7c941 in CHTMLSimpleNavigationWrapper::BSetProperty copy the symbol into
// a temporary before calling the base).
#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xba3300 (235 B)
bool CEdgeScroller::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symPageScroll("pagescroll");
    if (symName == s_symPageScroll) {
        bool bPageScroll = false;
        if (!FUN_b3bdc0(pchValue, &bPageScroll))
            return false;
        m_bPageScroll = bPageScroll;
        return true;
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}

} // namespace panorama

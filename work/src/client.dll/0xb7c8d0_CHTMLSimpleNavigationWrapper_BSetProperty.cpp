// src: RTTI (.?AVCHTMLSimpleNavigationWrapper@panorama@@ in client.dll); str "wrappedhtmlid"
// panorama::CHTMLSimpleNavigationWrapper::BSetProperty (client.dll 0xb7c8d0, 207 B): stores the "wrappedhtmlid"
// layout property as a symbol, everything else goes to CPanel2D::BSetProperty (IUIPanelClient slot 26).
// Recipe: panorama area, 14.29 --profile valve -- /Ob3 /fp:fast.
#include "source2/panorama_panels_p21.h"

namespace panorama {

// client.dll:0xb7c8d0 (207 B)
bool CHTMLSimpleNavigationWrapper::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symWrappedHTMLId("wrappedhtmlid");
    if (symName == s_symWrappedHTMLId) {
        CPanoramaSymbol symWrappedId(pchValue);
        m_symWrappedId.m_nId = symWrappedId.m_nId;
        return true;
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}

} // namespace panorama

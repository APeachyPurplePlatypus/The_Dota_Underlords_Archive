// src: RTTI (.?AVCHTML@panorama@@, .?AVCPanel2D@panorama@@, .?AVIHTMLResponses@panorama@@ in client.dll)
// Reconstructed Source 2 panorama::CHTML method (client.dll, 1 root / 3 RVAs / +174 B):
//   OnFocusChanged (0xb84550, 3-ch 174 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_panorama_html.h"

namespace panorama {

// client.dll:0xb84550 (3-chunk CHAININFO 174 B)
void CHTML::OnFocusChanged() {
    if (m_pPanel->GetParent()) {
        m_pPanel->GetParent()->ClientPtr()->OnChildStylesChanged(); // IUIPanelClient slot 33
    }
    if (m_bHasKeyFocus != PanelOps(this)->BHasKeyFocus()) {
        if (g_pHTMLUIEngine->GetHTMLSurface()) {
            IHTMLSurface* pSurface = g_pHTMLUIEngine->GetHTMLSurface();
            bool bFocus = PanelOps(this)->BHasKeyFocus();
            pSurface->SetKeyFocus(m_unBrowserHandle, bFocus);
        }
    }
}

} // namespace panorama

// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68); callback and field names: public Steamworks SDK isteamhtmlsurface.h
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_panorama_html.h"
#include "../../include/source2/client_panorama_html_events.h"

namespace panorama {

// client.dll:0xb81110 (450 B)
void CHTML::OnFinishedRequest(HTML_FinishedRequest_t* pParam) {
    if (pParam->unBrowserHandle != m_unBrowserHandle)
        return;
    if (m_bScalePageToUI && m_pPanel->GetActualUIScaleY() != 1.0f && g_pHTMLUIEngine->GetHTMLSurface()) {
        IHTMLSurface* pSurface = g_pHTMLUIEngine->GetHTMLSurface();
        float flScale = m_pPanel->GetActualUIScaleY();
        pSurface->SetPageScaleFactor(m_unBrowserHandle, flScale, 0, 0);
    }
    const char* pchPageTitle = pParam->pchPageTitle;
    if (!*pchPageTitle)
        pchPageTitle = m_strTitle.Get();
    OnFinishRequest(pParam->pchURL, pchPageTitle);
    DispatchEvent(HTMLFinishRequest(), this, pParam->pchURL, pchPageTitle);
}

} // namespace panorama

// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68); callback and field names: public Steamworks SDK isteamhtmlsurface.h
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_panorama_html.h"
#include "../../include/source2/client_panorama_html_events.h"

namespace panorama {

// client.dll:0xb821f0 (531 B)
void CHTML::OnBrowserURLChanged(HTML_URLChanged_t* pParam) {
    if (pParam->unBrowserHandle != m_unBrowserHandle)
        return;
    if (pParam->bNewNavigation) {
        OnURLChanged(pParam->pchURL, pParam->pchPostData, pParam->bIsRedirect);
        DispatchEvent(HTMLURLChanged(), this, pParam->pchURL, pParam->pchPageTitle);
    }
    DispatchEvent(HTMLLoadPage(), this, pParam->pchURL);
}

} // namespace panorama

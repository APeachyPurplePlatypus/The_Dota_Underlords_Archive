// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68); callback and field names: public Steamworks SDK isteamhtmlsurface.h
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_panorama_html.h"
#include "../../include/source2/client_panorama_html_events.h"

namespace panorama {

// client.dll:0xb81b00 (260 B)
void CHTML::OnOpenLinkInNewTab(HTML_OpenLinkInNewTab_t* pParam) {
    if (pParam->unBrowserHandle != m_unBrowserHandle)
        return;
    DispatchEventAsync(0.0f, HTMLOpenLinkInNewTab(), this, pParam->pchURL);
}

} // namespace panorama

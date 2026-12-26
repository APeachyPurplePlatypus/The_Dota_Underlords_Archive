// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68); callback and field names: public Steamworks SDK isteamhtmlsurface.h
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_panorama_html.h"
#include "../../include/source2/client_panorama_html_events.h"

namespace panorama {

// client.dll:0xb81590 (341 B)
void CHTML::OnJSConfirm(HTML_JSConfirm_t* pParam) {
    if (pParam->unBrowserHandle != m_unBrowserHandle)
        return;
    bool bHandled = false;
    DispatchEvent(HTMLJSConfirm(), this, pParam->pchMessage, &bHandled);
    if (!bHandled && g_pHTMLUIEngine->GetHTMLSurface())
        g_pHTMLUIEngine->GetHTMLSurface()->JSDialogResponse(m_unBrowserHandle, false);
}

} // namespace panorama

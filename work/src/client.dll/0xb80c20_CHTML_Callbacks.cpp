// src: RTTI (.?AVCHTML@panorama@@, client.dll vtable 0xcd4b68); Steamworks SDK isteamhtmlsurface.h
//      callback structs (HTML_CanGoBackAndForward_t, HTML_CloseBrowser_t);
//      events "HTMLBackForwardState" (0x104d0ac, 0xcd3da0) & "HTMLCloseWindow" (0x104d0c4, 0xcd3e28).
// panorama::CHTML SteamHTMLSurface event-dispatch callbacks:
//   CHTML::OnCanGoBackAndForward (client.dll:0xb80c20, 275 B, 5 chunks)
//   CHTML::OnCloseBrowser (client.dll:0xb80d60, 237 B, 3 chunks)
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_panorama_html.h"
#include "source2/client_panorama_html_events.h"

namespace panorama {

// client.dll:0xb80c20 (275 B, 5 chunks)
void CHTML::OnCanGoBackAndForward(HTML_CanGoBackAndForward_t* pParam) {
    if (pParam->unBrowserHandle != m_unBrowserHandle)
        return;
    m_bCanGoBack = pParam->bCanGoBack;
    m_bCanGoForward = pParam->bCanGoForward;
    DispatchEvent(HTMLBackForwardState(), this, m_bCanGoBack, m_bCanGoForward);
}

// client.dll:0xb80d60 (237 B, 3 chunks)
void CHTML::OnCloseBrowser(HTML_CloseBrowser_t* pParam) {
    if (pParam->unBrowserHandle != m_unBrowserHandle)
        return;
    DispatchEventAsync(0.0f, HTMLCloseWindow(), this);
}

} // namespace panorama

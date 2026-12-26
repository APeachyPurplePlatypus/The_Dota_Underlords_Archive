// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68); callback and field names: public Steamworks SDK isteamhtmlsurface.h
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_panorama_html.h"
#include "../../include/source2/client_panorama_html_events.h"
#include "../../include/source2/panorama/iuiwindow.h"

namespace panorama {

enum { eMouseCursor_Arrow = 1, eMouseCursor_Hand = 5 }; // guess: names

// client.dll:0xb834b0 (413 B)
void CHTML::OnLinkAtPosition(HTML_LinkAtPosition_t* pParam) {
    if (pParam->unBrowserHandle != m_unBrowserHandle)
        return;
    m_LinkAtPos.m_strURL = pParam->pchURL;
    m_LinkAtPos.m_bLiveLink = pParam->bLiveLink && !m_bIgnoreLiveLinks;
    m_LinkAtPos.m_bInput = pParam->bInput;
    DispatchEvent(HMTLLinkAtPosition(), this, m_LinkAtPos.m_strURL.Get(), m_LinkAtPos.m_bLiveLink);
    IUIWindow* pWindow = m_pPanel->GetParentWindow();
    pWindow->SetMouseCursor(m_LinkAtPos.m_bLiveLink && !m_LinkAtPos.m_strURL.IsEmpty() ? eMouseCursor_Hand : eMouseCursor_Arrow);
}

} // namespace panorama

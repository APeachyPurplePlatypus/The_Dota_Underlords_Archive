// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68); slot 87
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_panorama_html.h"
#include "../../include/source2/client_panorama_html_events.h"

namespace panorama {

// client.dll:0xb85d20 (282 B)
void CHTML::OnSetHTMLTitle(const char* pchTitle) {
    m_strTitle = pchTitle;
    DispatchEvent(HTMLTitle(), this, pchTitle);
}

} // namespace panorama

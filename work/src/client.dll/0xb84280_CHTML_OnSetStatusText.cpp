// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68); slot 89
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_panorama_html.h"
#include "../../include/source2/client_panorama_html_events.h"

namespace panorama {

// client.dll:0xb84280 (270 B)
void CHTML::OnSetStatusText(const char* pchText) {
    DispatchEvent(HTMLStatusText(), this, pchText);
}

} // namespace panorama

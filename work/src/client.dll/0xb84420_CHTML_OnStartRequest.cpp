// src: RTTI .?AVCHTML@panorama@@ (client.dll vtable 0xcd4b68); slot 82; a handler of the event can refuse the request
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_panorama_html.h"
#include "../../include/source2/client_panorama_html_events.h"

namespace panorama {

// client.dll:0xb84420 (296 B)
bool CHTML::OnStartRequest(const char* pchURL, const char* pchTarget, const char* pchPostData, bool bIsRedirect) {
    bool bAllow = true;
    DispatchEvent(HTMLStartRequest(), this, pchURL, &bAllow);
    return bAllow;
}

} // namespace panorama

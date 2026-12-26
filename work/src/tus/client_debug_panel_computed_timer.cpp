// src: client.dll panorama::CDebugPanelComputed (see the header). Area panorama.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama/debug_panel_computed.h"

namespace panorama {

// client.dll:0xb8e560
void CDebugPanelComputed::OnRefreshTimer() {
    if (m_pPanel->IsVisible())
        Build();
    m_RefreshTimer.Schedule(50000.0);
}

} // namespace panorama

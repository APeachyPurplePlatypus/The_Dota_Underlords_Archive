// src: client.dll panorama::CDebugLayout (see the header). Area panorama.
#define SOURCE2_NO_GLOBAL_NEW
#include "../client.dll/include/panorama_debug_layout.h"

namespace panorama {

// client.dll:0xb89a60
bool CDebugLayout::OnShowDebugDevInfo(bool bShow) {
    if (bShow != m_bShowDevInfo) {
        m_bShowDevInfo = bShow;
        Rebuild(true);
    }
    return false;
}

} // namespace panorama

// src: RTTI (.?AVCGrid@panorama@@, .?AVCPanel2D@panorama@@ in client.dll)
// Reconstructed Source 2 panorama::CGrid navigation methods (2 RVAs in client.dll):
//   OnNavigate (0xb9fa40, 192 B, inline switch jump table), OnMoveToEnd (0xb9fb00, 91 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

struct GridSelectionChangedTag {};

struct CGridEventHelpers {
    static void DispatchSelectionChanged(GridSelectionChangedTag tag, CGrid* pGrid); // src: client.dll:0xb992d0
};

// client.dll:0xb9fa40 (192 B)
bool CGrid::OnNavigate(int32_t nRepeats, uint8_t eDir) {
    switch (eDir) {
    case 1:
        if (OnTabForward(nRepeats)) return true;
        break;
    case 4:
        if (OnMoveRight(nRepeats)) return true;
        break;
    case 2:
        if (OnTabBackward(nRepeats)) return true;
        break;
    case 8:
        if (OnMoveLeft(nRepeats)) return true;
        break;
    case 16:
        if (OnMoveDown(nRepeats)) return true;
        break;
    case 32:
        if (OnMoveUp(nRepeats)) return true;
        break;
    default:
        break;
    }
    return false;
}

// client.dll:0xb9fb00 (91 B)
bool CGrid::OnMoveToEnd() {
    if (!m_pPanel->IsEnabled()) {
        return true;
    }
    int32_t nCount = GetItemCount();
    if (nCount > 0) {
        GetItem(nCount - 1)->m_pPanel->UpdateFocusInContext(); // IUIPanel slot 183
        GridSelectionChangedTag tag;
        CGridEventHelpers::DispatchSelectionChanged(tag, this);
        return true;
    }
    return false;
}

} // namespace panorama

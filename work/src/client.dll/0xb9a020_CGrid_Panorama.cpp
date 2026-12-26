// src: RTTI (.?AVCGrid@panorama@@ in client.dll; str "Flick" @ 0xcd8bc8)
// Reconstructed Source 2 panorama::CGrid straight-line virtual methods (6 RVAs):
//   OnMouseEvent (0xb9e570, 66 B), OnMoveUp (0xb9f290, 68 B), OnMoveDown (0xb9ee00, 71 B),
//   IsScrollingAnyDirection (0xb9a020, 84 B), HasScrollTargetChanged (0xb9a080, 90 B),
//   InvalidateGridLayout (0xb9dba0, 97 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`; HasScrollTargetChanged requires /fp:fast)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xb9e570 (66 B)
bool CGrid::OnMouseEvent(CGridMouseEvent* pEv) {
    if (pEv->m_nState == 0 && m_bDragging) {
        m_bDragging = false;
        ResetDragState(0);
    }
    return BaseOnMouseEvent(pEv);
}

// client.dll:0xb9f290 (68 B)
bool CGrid::OnMoveUp(int nCount) {
    if (!m_pPanel->IsEnabled()) {
        return true;
    }
    return MoveSelection(k_eGridMove_Up, nCount);
}

// client.dll:0xb9ee00 (71 B)
bool CGrid::OnMoveDown(int nCount) {
    if (!m_pPanel->IsEnabled()) {
        return true;
    }
    return MoveSelection(k_eGridMove_Down, nCount);
}

// client.dll:0xb9a020 (84 B)
bool CGrid::IsScrollingAnyDirection() {
    return BCanCustomScrollUp() || BCanCustomScrollDown() || BCanCustomScrollLeft() || BCanCustomScrollRight();
}

// client.dll:0xb9a080 (90 B)
bool CGrid::HasScrollTargetChanged() {
    float flTarget = m_flScrollScale;
    if (m_nScrollAxis == 0) {
        flTarget *= m_flHorizontalStep;
    } else {
        flTarget *= m_flVerticalStep;
    }
    flTarget = flTarget * static_cast<float>(m_nItemCount) + m_flScrollOffset;
    return GetCurrentScrollPos() != flTarget;
}

// client.dll:0xb9dba0 (97 B)
void CGrid::InvalidateGridLayout() {
    ++m_nLayoutVersion;
    m_bDirty = true;
    if (m_pPanel->HasClass("Flick")) {
        m_pPanel->RemoveClass("Flick");
        m_pPanel->ApplyStyles(true); // IUIPanel slot 70
        RefreshGridLayout();
    }
}

} // namespace panorama

// src: RTTI (.?AVCEdgeScrollBar@panorama@@, .?AVCBaseScrollBar@panorama@@ in client.dll;
//      str "CanScrollHorizontal" @ 0xcd9880, str "CanScrollVertical" @ 0xcd9898,
//      str "AtMinimum" @ 0xcd98b0, str "AtMaximum" @ 0xcd98c0)
// Reconstructed Source 2 panorama::CEdgeScrollBar methods (4 RVAs in client.dll):
//   GetScrollPos (0xba47d0, 132 B), SetEdgeRangeSize (0xba4f00, 137 B),
//   UpdateFromParentScroll (0xba4f90, 138 B), ~CEdgeScrollBar (0xba3220, 147 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xba3220 (147 B — scalar deleting destructor)
CEdgeScrollBar::~CEdgeScrollBar() {
    CPanel2D* pParent = GetParentClient();
    if (pParent) {
        pParent->m_pPanel->RemoveClass(m_bHorizontal ? "CanScrollHorizontal" : "CanScrollVertical");
    }
}

// client.dll:0xba47d0 (132 B — IUIScrollBar secondary base method)
float CEdgeScrollBar::GetScrollPos() {
    if (m_bHorizontal) {
        return -GetParentClient()->m_pPanel->GetScrollOffsetX();
    }
    return -GetParentClient()->m_pPanel->GetScrollOffsetY();
}

// client.dll:0xba4f00 (137 B — IUIScrollBar secondary base method)
void CEdgeScrollBar::SetEdgeRangeSize(float flMin, float flMax) {
    BaseSetRangeAndWindow(flMin, flMax, true);
    bool bAtMin = !(GetScrollPos() > 0.0f);
    m_pPanel->SetHasClass("AtMinimum", bAtMin);
    float flEnd = GetScrollPos();
    flEnd += GetWindowSize();
    float flRangeMax = GetRangeMax();
    m_pPanel->SetHasClass("AtMaximum", flEnd >= flRangeMax);
}

// client.dll:0xba4f90 (138 B)
void CEdgeScrollBar::UpdateFromParentScroll() {
    float flPos;
    if (m_bHorizontal) {
        flPos = GetParentClient()->UIPanel()->GetScrollPosX();
    } else {
        flPos = GetParentClient()->UIPanel()->GetScrollPosY();
    }
    SetScrollPosition(flPos, true);
}

} // namespace panorama

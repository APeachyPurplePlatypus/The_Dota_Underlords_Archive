// src: RTTI .?AVCEdgeScrollBar@panorama@@ (client.dll vtables 0xcd94e0 and 0xcd9770); strings "MinButton", "MaxButton",
//      "EdgeScrollButton", "Horizontal", "Vertical", "PageScroll", "CanScrollHorizontal", "CanScrollVertical", "AtMinimum", "AtMaximum".
// Recipe: panorama area, 14.29.30148 valve /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_panel2d.h"
#include "source2/panorama/scroll_bar.h"

namespace panorama {

// client.dll:0xba3220 (147 B as the deleting destructor)
CEdgeScrollBar::~CEdgeScrollBar()
{
    if (CPanel2D* pParent = GetParentClient())
        pParent->m_pPanel->RemoveClass(m_bHorizontal ? "CanScrollHorizontal" : "CanScrollVertical");
}

// client.dll:0xba47d0 (132 B)
float CEdgeScrollBar::GetDisplayedScrollPos()
{
    if (m_bHorizontal)
        return -GetParentClient()->m_pPanel->GetScrollOffsetX();
    return -GetParentClient()->m_pPanel->GetScrollOffsetY();
}

// client.dll:0xba4f00 (137 B)
void CEdgeScrollBar::SetScrollPosition(float flPos, bool bImmediate)
{
    MoveTo(flPos, bImmediate, true);
    bool bAtMinimum = GetScrollPos() <= 0.0f;
    m_pPanel->SetHasClass("AtMinimum", bAtMinimum);
    bool bAtMaximum = GetScrollPos() + GetWindowSize() >= GetRangeMax();
    m_pPanel->SetHasClass("AtMaximum", bAtMaximum);
}

// client.dll:0xba4f90 (138 B)
void CEdgeScrollBar::SyncScrollPosition()
{
    float flPos;
    if (m_bHorizontal)
        flPos = GetParentClient()->UIPanel()->GetScrollPosX();
    else
        flPos = GetParentClient()->UIPanel()->GetScrollPosY();
    SetScrollPosition(flPos, true);
}

} // namespace panorama

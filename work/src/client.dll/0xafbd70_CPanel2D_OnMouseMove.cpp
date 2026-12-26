// src: RTTI (.?AVCPanel2D@panorama@@, vtable slot 19); str "DragScrollZoneHorizontal", "DragScrollSpeedHorizontal",
//      "DragScrollZoneVertical", "DragScrollSpeedVertical". While something is dragged, the mouse near an edge scrolls the
//      closest parent that can scroll.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuiwindow.h"

namespace panorama {

const uint32_t k_nDefaultDragScrollZone = 20;
const uint32_t k_nDefaultDragScrollSpeed = 50;

// client.dll:0xafbd70
void CPanel2D::OnMouseMove(float x, float y) {
    if (!m_pPanel->GetParentWindow()->UIWindowInput()->IsDragActive())
        return;

    CPanel2D* pPanel = this;
    while (pPanel) {
        if (pPanel->m_pPanel->BCanScrollDown() || pPanel->m_pPanel->BCanScrollUp() || pPanel->m_pPanel->BCanScrollLeft() || pPanel->m_pPanel->BCanScrollRight())
            break;
        pPanel = pPanel->GetParentClient();
    }
    if (!pPanel)
        return;

    float flZoneHorizontal = pPanel->m_pPanel->GetAttribute("DragScrollZoneHorizontal", k_nDefaultDragScrollZone);
    float flSpeedHorizontal = pPanel->m_pPanel->GetAttribute("DragScrollSpeedHorizontal", k_nDefaultDragScrollSpeed);
    float flZoneVertical = pPanel->m_pPanel->GetAttribute("DragScrollZoneVertical", k_nDefaultDragScrollZone);
    float flSpeedVertical = pPanel->m_pPanel->GetAttribute("DragScrollSpeedVertical", k_nDefaultDragScrollSpeed);

    float flOffsetX = 0.0f;
    float flOffsetY = 0.0f;
    GetPositionWithinAncestor(pPanel, &flOffsetX, &flOffsetY);
    float flMouseX = flOffsetX + x;
    float flMouseY = flOffsetY + y;

    if (pPanel->m_pPanel->BCanScrollLeft() || pPanel->m_pPanel->BCanScrollRight()) {
        float flWidth = pPanel->m_pPanel->GetActualLayoutWidth();
        if (flMouseX < flZoneHorizontal && pPanel->m_pPanel->BCanScrollLeft())
            pPanel->ScrollHorizontally(-flSpeedHorizontal, false);
        else if (flMouseX > flWidth - flZoneHorizontal && pPanel->m_pPanel->BCanScrollRight())
            pPanel->ScrollHorizontally(flSpeedHorizontal, false);
    }

    if (pPanel->m_pPanel->BCanScrollUp() || pPanel->m_pPanel->BCanScrollDown()) {
        float flHeight = pPanel->m_pPanel->GetActualLayoutHeight();
        if (flMouseY < flZoneVertical && pPanel->m_pPanel->BCanScrollUp())
            pPanel->ScrollVertically(-flSpeedVertical, false);
        else if (flMouseY > flHeight - flZoneVertical && pPanel->m_pPanel->BCanScrollDown())
            pPanel->ScrollVertically(flSpeedVertical, false);
    }
}

} // namespace panorama

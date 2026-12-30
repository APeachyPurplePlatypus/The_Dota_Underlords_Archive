#include <float.h>
#include "include/panorama_grid_visible_children.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

// src: guess - CGrid::RefreshGridLayout, called from CGrid event handlers in client.dll.
void CGrid::RefreshGridLayout() {
    if (!GetVisibleChildCount())
        return;

    for (int i = 0; i < GetVisibleChildCount(); ++i) {
        IUIPanelStyle* style = GetVisibleChild(i)->m_pPanel->AccessIUIStyleDirty();
        style->FinishPropertyTransition(g_SymPosition, true);
    }

    CUILength x = {FLT_MIN, 0};
    CUILength y = {FLT_MIN, 0};
    CUILength z = {FLT_MIN, 0};
    GetVisibleChild(0)->GetPosition(&x, &y, &z, true);
    const float position = m_nScrollAxis == 0 ? x.m_flValue : y.m_flValue;
    CalculateScrollPosition(-position, m_nItemCount, m_flScrollOffset);

    m_bDirty = true;
    m_bScrolling = false;
    m_bScrollPositionDirty = true;
    m_pPanel->InvalidatePosition();
}

} // namespace panorama

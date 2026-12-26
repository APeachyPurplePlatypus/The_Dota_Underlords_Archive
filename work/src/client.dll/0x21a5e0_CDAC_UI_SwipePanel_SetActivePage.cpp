// src: RTTI CDAC_UI_SwipePanel, client.dll 0x21a5e0
// src: guess - SetActivePage wraps the index, scrolls and dispatches the two swipe events.
#include "source2/client_dac_ui_swipe_panel.h"
#include "source2/client_panorama_swipe_talent_event_parsers.h"
#include "source2/panorama_fillcolor_p17.h"
#include <float.h>

using namespace panorama;

extern CPanoramaSymbol g_Event_SwipedTo;      // src: str SwipedTo
extern CPanoramaSymbol g_Event_SwipedToPanel; // src: str SwipedToPanel

bool CDAC_UI_SwipePanel::SetActivePage(int nPage, bool bImmediate) {
    int count = m_nPageCount ? m_nPageCount : GetChildCount();
    if (m_bWrap) {
        if (nPage == count)
            nPage = 0;
        else if (nPage == -1)
            nPage = count - 1;
    }
    if (nPage >= 0 && nPage < count)
        m_nCurrentPage = nPage;

    CUILength x = {FLT_MIN, 0};
    CUILength y = {FLT_MIN, 0};
    CUILength z = {FLT_MIN, 0};
    ForwardStyleApply(x, y, z, true);

    int offset = m_nPageSize;
    if (!offset) {
        for (int i = 0; i < GetChildCount() && i < m_nCurrentPage; ++i) {
            CPanel2D* child = GetChild(i);
            if (m_direction == Vertical)
                offset += child->m_pPanel->GetActualLayoutHeight() / m_pPanel->GetActualUIScaleY();
            else if (m_direction == Horizontal)
                offset += child->m_pPanel->GetActualLayoutWidth() / m_pPanel->GetActualUIScaleX();
        }
    } else {
        offset *= m_nCurrentPage;
    }

    // P21 helper names follow the shipped targets. See the axis note in panel2d.h.
    if (m_direction == Vertical)
        SetHorizontalScrollPosition(offset * m_pPanel->GetActualUIScaleY(), bImmediate);
    else if (m_direction == Horizontal)
        SetVerticalScrollPosition(offset * m_pPanel->GetActualUIScaleX(), bImmediate);

    if (!offset && bImmediate)
        m_bRefreshPage = true;

    if (!m_nPageSize) {
        if (CPanel2D* active = GetChild(m_nCurrentPage)) {
            if (UIEngine()->AnyHandlerRegisteredForEvent(g_Event_SwipedTo))
                UIEngine()->DispatchEvent(CreateUIEvent_SwipedTo(active));
            if (UIEngine()->AnyHandlerRegisteredForEvent(g_Event_SwipedToPanel))
                UIEngine()->DispatchEvent(CreateUIEvent_SwipedToPanel(active));
        }
    }
    return true;
}

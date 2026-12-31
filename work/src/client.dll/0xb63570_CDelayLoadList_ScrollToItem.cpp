// src: RTTI - panorama::CDelayLoadList and CUIPanelEvent3<int, ScrollBehavior_t, bool>.
#define SOURCE2_NO_GLOBAL_NEW
#include <algorithm>
#include "source2/panorama/delay_load_list.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama_event.h"

namespace panorama {

extern CUIEventType g_EventType_ScrollToDelayLoadListItem; // src: str "ScrollToDelayLoadListItem", client.dll:0x104ce20

static void SubtractPadding(IUIPanel* pPanel, float& width, float& height) {
    float left, top, right, bottom;
    pPanel->AccessIUIStyle()->GetPaddingAndBorder(width, height, false, &left, &top, &right, &bottom);
    width = width - left - right;
    height = height - top - bottom;
}

// src: guess - client.dll:0xb63570 scrolls to a loaded child or estimates its bounds.
void CDelayLoadList::ScrollToItem(int nIndex, ScrollBehavior_t eBehavior, bool bImmediate) {
    if (CPanel2D* pChild = GetChild(nIndex - m_LastRange.m_nFirst)) {
        pChild->m_pPanel->ScrollParentToMakePanelFit(eBehavior, bImmediate);
        return;
    }

    if (!UIPanel()->HasBeenLayedOut()) {
        delete static_cast<IUIEvent*>(m_pOwned);
        m_pOwned = new CUIPanelEvent3<int, ScrollBehavior_t, bool>(
            g_EventType_ScrollToDelayLoadListItem, UIPanel(), nIndex, eBehavior, bImmediate);
        return;
    }
    if (!UIPanel()->HasBeenLayedOut() || nIndex < 0 || nIndex >= m_nField28)
        return;

    float width = m_pPanel->GetActualLayoutWidth();
    float height = m_pPanel->GetActualLayoutHeight();
    SubtractPadding(m_pPanel, width, height);
    float itemWidth, itemHeight;
    GetItemSize(width, height, &itemWidth, &itemHeight);
    float spacing = GetGroupMargin(width, height);
    uint8_t flow = 1;
    m_pPanel->AccessIUIStyle()->GetFlowChildren(&flow);

    float x = 0, y = 0;
    int groupSize = m_nField3C;
    if (groupSize <= 0) {
        groupSize = 1;
        spacing = 0;
    }

    switch (flow) {
    case 2:
        y = nIndex * itemHeight + (nIndex / groupSize) * spacing;
        break;
    case 3:
        x = nIndex * itemWidth + (nIndex / groupSize) * spacing;
        break;
    case 6:
    case 10: {
        int rows = static_cast<int>((std::max)(height / itemHeight, 1.0f));
        int column = nIndex / rows;
        x = column * itemWidth + (column / groupSize) * spacing;
        y = (nIndex % rows) * itemHeight;
        break;
    }
    case 7: {
        int columns = static_cast<int>((std::max)(width / itemWidth, 1.0f));
        int row = nIndex / columns;
        x = (nIndex % columns) * itemWidth + (row / groupSize) * spacing;
        y = row * itemHeight;
        break;
    }
    }
    m_pPanel->ScrollToFitRegion(x, x + itemWidth, y, y + itemHeight, eBehavior, false, bImmediate);
}

} // namespace panorama

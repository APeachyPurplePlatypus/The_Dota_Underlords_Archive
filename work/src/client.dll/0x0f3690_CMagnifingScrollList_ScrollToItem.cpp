// src: RTTI .?AVCMagnifingScrollList@panorama@@; event type client.dll:0x104ce20 ("ScrollToDelayLoadListItem")
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_magnifing_scroll_list.h"
#include "source2/panorama_event.h"

// src: event registration "ScrollToDelayLoadListItem" (client.dll:0x06f610); out of line at client.dll:0x0f29e0
class ScrollToDelayLoadListItem {
public:
    static CUIEventType s_EventType; // src: client.dll:0x104ce20

    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, int nItem, panorama::ScrollBehavior_t eBehavior, bool bImmediate) {
        return new panorama::CUIPanelEvent3<int, panorama::ScrollBehavior_t, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, nItem,
                                                                                   eBehavior, bImmediate);
    }
};

namespace panorama {

// client.dll:0xf3690 (484 B)
void CMagnifingScrollList::ScrollToItem(int nItem, ScrollBehavior_t eBehavior, bool bImmediate) {
    CPanel2D* pItem = GetChild(nItem - m_VisibleRange.m_nFirst);
    if (pItem) {
        pItem->m_pPanel->ScrollParentToMakePanelFit(eBehavior, bImmediate);
        return;
    }
    if (!UIPanel()->HasBeenLayedOut()) {
        delete m_pPendingScrollEvent;
        m_pPendingScrollEvent = ScrollToDelayLoadListItem::MakeEvent(this, nItem, eBehavior, bImmediate);
        return;
    }
    if (UIPanel()->HasBeenLayedOut() && nItem >= 0 && nItem < m_nItemCount) {
        m_pPanel->ScrollToFitRegion(m_vecItemRects[nItem].m_flX, m_vecItemRects[nItem].m_flX + m_vecItemRects[nItem].m_flWidth, m_vecItemRects[nItem].m_flY,
                                    m_vecItemRects[nItem].m_flY + m_vecItemRects[nItem].m_flHeight, eBehavior, false, bImmediate);
    }
}

} // namespace panorama

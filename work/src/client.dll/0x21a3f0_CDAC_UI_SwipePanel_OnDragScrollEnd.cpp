// src: RTTI .?AVCDAC_UI_SwipePanel@@ (handler registered by the constructor client.dll:0x21a210)
#include "source2/client_dac_ui_swipe_panel.h"
#include "source2/client_panorama_swipe_talent_event_parsers.h"

// client.dll:0x21a3f0
bool CDAC_UI_SwipePanel::OnDragScrollEnd(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, int nDeltaX, int nDeltaY,
                                         float flVelocityX, float flVelocityY) {
    const float flSwipeVelocity = 500.0f;
    if (flVelocityY > flSwipeVelocity) {
        if (m_direction == Vertical && nDeltaX != 0 && nDeltaX != m_pPanel->GetActualRenderWidth())
            panorama::UIEngine()->DispatchEvent(CreateUIEvent_SwipeDown(this));
    } else if (flVelocityY < -flSwipeVelocity) {
        if (m_direction == Vertical && nDeltaX != 0 && nDeltaX != m_pPanel->GetActualRenderWidth())
            panorama::UIEngine()->DispatchEvent(CreateUIEvent_SwipeUp(this));
    }

    if (flVelocityX > flSwipeVelocity) {
        if (m_direction == Horizontal) {
            panorama::UIEngine()->DispatchEvent(CreateUIEvent_SwipeRight(this));
            return true;
        }
    } else if (flVelocityX < -flSwipeVelocity) {
        if (m_direction == Horizontal) {
            panorama::UIEngine()->DispatchEvent(CreateUIEvent_SwipeLeft(this));
            return true;
        }
    }
    SetActivePage(m_nCurrentPage, false);
    return true;
}

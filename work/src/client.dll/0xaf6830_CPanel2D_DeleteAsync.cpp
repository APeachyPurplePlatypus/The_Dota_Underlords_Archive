// src: event names from the registrars of the event types below; event classes from RTTI (.?AVCUIPanelEvent0@panorama@@).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"

namespace panorama {

struct DeletePanel {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c2a8
    static CUIEventType s_EventType;   // src: client.dll:0x104c2a8
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0xaf6830
void CPanel2D::DeleteAsync(float flDelay) {
    UIEngine()->SetPanelWaitingAsyncDelete(UIPanel());
    DispatchEventAsync(flDelay, DeletePanel(), this);
}

} // namespace panorama

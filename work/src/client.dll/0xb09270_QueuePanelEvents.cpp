// src: event names from the registrars of the event types below; event classes from RTTI (.?AVCUIPanelEvent0@panorama@@,
//      .?AVCUIEvent0@panorama@@, client.dll).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/p5_panorama_buttons.h"

namespace panorama {

// guess: name. The event descriptor is passed by value and is empty: callers leave its register unset. Nothing is
// created when no handler listens for the event type. See also 0xb7a850_DispatchEventAsync_PanelEvents.cpp.
template <typename EVENT>
void DispatchEventAsync(EVENT, IUIPanelClient* pTarget) {
    if (UIEngine()->AnyHandlerRegisteredForEvent(EVENT::s_symEvent))
        UIEngine()->DispatchEventAsync(0.0f, EVENT::MakeEvent(pTarget));
}

// Event descriptors. s_symEvent and s_EventType are the same global: the registry takes the symbol, a new event its id.
struct FindLongestStringForLocVariable {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104ba94
    static CUIEventType s_EventType;   // src: client.dll:0x104ba94
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct UpdateFocusAndDirtyChildStyles {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104bb08
    static CUIEventType s_EventType;   // src: client.dll:0x104bb08
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0xb09270
template void DispatchEventAsync<FindLongestStringForLocVariable>(FindLongestStringForLocVariable, IUIPanelClient*);
// client.dll:0xb1a190
// guess: name. Takes only the panel (first register); no direct caller or reference found in client.dll.
void QueueUpdateFocusAndDirtyChildStyles(IUIPanelClient* pTarget) {
    if (UIEngine()->AnyHandlerRegisteredForEvent(UpdateFocusAndDirtyChildStyles::s_symEvent))
        UIEngine()->DispatchEventAsync(0.0f, UpdateFocusAndDirtyChildStyles::MakeEvent(pTarget));
}

} // namespace panorama

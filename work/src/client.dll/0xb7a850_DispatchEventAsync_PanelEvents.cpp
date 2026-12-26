// src: event names from the registrars (str at client.dll:0x104d040, 0x104d1f8, 0x104d1c0, 0x104d2e8, 0x104ddc8);
//      RTTI .?AVCUIPanelEvent0@panorama@@, .?AVCUIEvent0@panorama@@.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/p5_panorama_buttons.h"

namespace panorama {

// guess: name. Queues an argument-free event for a panel, unless nothing listens for its type. The event descriptor is
// passed by value and is empty: callers leave its register unset (client.dll:0xb80898, 0xb9b8be).
template <typename EVENT>
void DispatchEventAsync(float flDelay, EVENT, IUIPanelClient* pTarget) {
    if (UIEngine()->AnyHandlerRegisteredForEvent(EVENT::s_symEvent))
        UIEngine()->DispatchEventAsync(flDelay, EVENT::MakeEvent(pTarget));
}

// Event descriptors. s_symEvent and s_EventType are the same global: the registry takes the symbol, a new event its id.
struct HTMLFormFocusPending {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d0f0
    static CUIEventType s_EventType;   // src: client.dll:0x104d0f0
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct GridFlickTimeout {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d224
    static CUIEventType s_EventType;   // src: client.dll:0x104d224
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct GridMotionTimeout {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d208
    static CUIEventType s_EventType;   // src: client.dll:0x104d208
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct ScrollFlickTimeout {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d308
    static CUIEventType s_EventType;   // src: client.dll:0x104d308
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct TextInputDaisyWheelOnGamePadAnalogTriggersChanged {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104de18
    static CUIEventType s_EventType;   // src: client.dll:0x104de18
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0xb7a850
template void DispatchEventAsync<HTMLFormFocusPending>(float, HTMLFormFocusPending, IUIPanelClient*);
// client.dll:0xb994d0
template void DispatchEventAsync<GridFlickTimeout>(float, GridFlickTimeout, IUIPanelClient*);
// client.dll:0xb995e0
template void DispatchEventAsync<GridMotionTimeout>(float, GridMotionTimeout, IUIPanelClient*);
// client.dll:0xbaaa90
template void DispatchEventAsync<ScrollFlickTimeout>(float, ScrollFlickTimeout, IUIPanelClient*);
// client.dll:0xbb9bf0
template void DispatchEventAsync<TextInputDaisyWheelOnGamePadAnalogTriggersChanged>(float, TextInputDaisyWheelOnGamePadAnalogTriggersChanged, IUIPanelClient*);

} // namespace panorama

// src: event names from the registrars of the event types below; event classes from RTTI (.?AVCUIPanelEvent0@panorama@@,
//      .?AVCUIEvent0@panorama@@, .?AV?$CUIPanelEvent1@H@panorama@@, .?AV?$CUIEvent1@_N@panorama@@, client.dll).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/p5_panorama_buttons.h"

namespace panorama {

// guess: name. Sends an event to a panel at once, unless nothing listens for its type; returns the engine's result. The
// event descriptor is passed by value and is empty: callers leave its register unset. The delayed form is in
// 0xb7a850_DispatchEventAsync_PanelEvents.cpp.
template <typename EVENT, typename... ARGS>
bool DispatchEvent(EVENT, IUIPanelClient* pTarget, ARGS... args) {
    if (!UIEngine()->AnyHandlerRegisteredForEvent(EVENT::s_symEvent))
        return false;
    return UIEngine()->DispatchEvent(EVENT::MakeEvent(pTarget, args...));
}

// Event descriptors. s_symEvent and s_EventType are the same global: the registry takes the symbol, a new event its id.
struct MoviePlayerUIVisible {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cd8c
    static CUIEventType s_EventType;   // src: client.dll:0x104cd8c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct SlottedSliderValueChanged {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104cf4c
    static CUIEventType s_EventType;   // src: client.dll:0x104cf4c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int32_t arg0) {
        return new CUIPanelEvent1<int32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

struct HTMLStopMousePanning {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d0c0
    static CUIEventType s_EventType;   // src: client.dll:0x104d0c0
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct DebugStyleStatus {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d190
    static CUIEventType s_EventType;   // src: client.dll:0x104d190
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool arg0) {
        return new CUIEvent1<bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

struct UpdateStyleInMemory {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d1ac
    static CUIEventType s_EventType;   // src: client.dll:0x104d1ac
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct ChildIndexSelected {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d220
    static CUIEventType s_EventType;   // src: client.dll:0x104d220
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, int32_t arg0) {
        return new CUIPanelEvent1<int32_t>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, arg0);
    }
};

struct GridDirectionalMove {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d21c
    static CUIEventType s_EventType;   // src: client.dll:0x104d21c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct GridStoppingFastMotion {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d210
    static CUIEventType s_EventType;   // src: client.dll:0x104d210
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0xb54640
template bool DispatchEvent<MoviePlayerUIVisible>(MoviePlayerUIVisible, IUIPanelClient*);
// client.dll:0xb73260
template bool DispatchEvent<SlottedSliderValueChanged, int32_t>(SlottedSliderValueChanged, IUIPanelClient*, int32_t);
// client.dll:0xb7a750
template bool DispatchEvent<HTMLStopMousePanning>(HTMLStopMousePanning, IUIPanelClient*);
// client.dll:0xb912c0
template bool DispatchEvent<DebugStyleStatus, bool>(DebugStyleStatus, IUIPanelClient*, bool);
// client.dll:0xb913e0
template bool DispatchEvent<UpdateStyleInMemory>(UpdateStyleInMemory, IUIPanelClient*);
// client.dll:0xb991b0
template bool DispatchEvent<ChildIndexSelected, int32_t>(ChildIndexSelected, IUIPanelClient*, int32_t);
// client.dll:0xb992d0
template bool DispatchEvent<GridDirectionalMove>(GridDirectionalMove, IUIPanelClient*);
// client.dll:0xb993d0
template bool DispatchEvent<GridStoppingFastMotion>(GridStoppingFastMotion, IUIPanelClient*);

} // namespace panorama

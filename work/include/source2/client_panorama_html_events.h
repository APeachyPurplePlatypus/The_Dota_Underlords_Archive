#pragma once
// src: event names from the registrars of the event types (client.dll:0x0707f0 HTMLJSAlert, 0x070d40 HTMLTitle, ...); event classes from
//      RTTI (.?AV?$CUIPanelEvent1@PEBD@panorama@@, .?AV?$CUIPanelEvent2@PEBDPEBD@panorama@@, .?AV?$CUIPanelEvent2@PEBDPEA_N@panorama@@,
//      .?AV?$CUIPanelEvent2@PEBD_N@panorama@@, client.dll)
// The events that panorama::CHTML sends to its own panel, and the two send helpers (public panorama uievent.h: DispatchEvent,
// DispatchEventAsync).
#include "source2/panorama_event.h"

namespace panorama {

// Sends an event to a panel at once, unless nothing listens for its type. The descriptor is passed by value and is empty.
template <typename EVENT, typename... ARGS>
inline bool DispatchEvent(EVENT, IUIPanelClient* pTarget, ARGS... args) {
    if (!UIEngine()->AnyHandlerRegisteredForEvent(EVENT::s_symEvent))
        return false;
    return UIEngine()->DispatchEvent(EVENT::MakeEvent(pTarget, args...));
}

template <typename EVENT, typename... ARGS>
inline void DispatchEventAsync(float flDelay, EVENT, IUIPanelClient* pTarget, ARGS... args) {
    if (UIEngine()->AnyHandlerRegisteredForEvent(EVENT::s_symEvent))
        UIEngine()->DispatchEventAsync(flDelay, EVENT::MakeEvent(pTarget, args...));
}

// Event descriptors. s_symEvent and s_EventType are the same global: the registry takes the symbol, a new event its id.
struct HTMLURLChanged {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d080
    static CUIEventType s_EventType;   // src: client.dll:0x104d080
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, const char* a1) {
        return new CUIPanelEvent2<const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

struct HTMLLoadPage {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d084
    static CUIEventType s_EventType;   // src: client.dll:0x104d084
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0) {
        return new CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

struct HTMLFinishRequest {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d088
    static CUIEventType s_EventType;   // src: client.dll:0x104d088
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, const char* a1) {
        return new CUIPanelEvent2<const char*, const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

struct HTMLTitle {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d08c
    static CUIEventType s_EventType;   // src: client.dll:0x104d08c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0) {
        return new CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

struct HTMLStatusText {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d090
    static CUIEventType s_EventType;   // src: client.dll:0x104d090
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0) {
        return new CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

struct HTMLJSAlert {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d094
    static CUIEventType s_EventType;   // src: client.dll:0x104d094
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, bool* a1) {
        return new CUIPanelEvent2<const char*, bool*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

struct HTMLJSConfirm {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d098
    static CUIEventType s_EventType;   // src: client.dll:0x104d098
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, bool* a1) {
        return new CUIPanelEvent2<const char*, bool*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

struct HMTLLinkAtPosition {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d09c
    static CUIEventType s_EventType;   // src: client.dll:0x104d09c
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, bool a1) {
        return new CUIPanelEvent2<const char*, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

struct HTMLOpenLinkInNewTab {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d0a4
    static CUIEventType s_EventType;   // src: client.dll:0x104d0a4
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0) {
        return new CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0);
    }
};

struct HTMLBackForwardState {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d0ac (str "HTMLBackForwardState" @ 0xcd3da0)
    static CUIEventType s_EventType;   // src: client.dll:0x104d0ac
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, bool a0, bool a1) {
        return new CUIPanelEvent2<bool, bool>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

struct HTMLCloseWindow {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d0c4 (str "HTMLCloseWindow" @ 0xcd3e28)
    static CUIEventType s_EventType;   // src: client.dll:0x104d0c4
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget) {
        return new CUIPanelEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

struct HTMLStartRequest {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104d0d4
    static CUIEventType s_EventType;   // src: client.dll:0x104d0d4
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* a0, bool* a1) {
        return new CUIPanelEvent2<const char*, bool*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, a0, a1);
    }
};

} // namespace panorama

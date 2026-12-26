#pragma once
// Sending of a panorama event through its descriptor. src: client.dll:0xb54640, 0xb73260, 0xb7a3e0, 0xb7a750, 0xb912c0
#include "../panorama_event.h"
#include "iuiengine.h"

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

} // namespace panorama

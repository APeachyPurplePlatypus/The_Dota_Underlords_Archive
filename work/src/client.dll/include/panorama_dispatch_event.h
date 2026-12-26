#pragma once
// The two inline helpers that send a panorama event to a panel. The event descriptor types they take are declared at the
// users: s_symEvent and s_EventType are the same global (the registry takes the symbol, a new event its id).
// src: the inline copies in client.dll 0xb54640, 0xb7a850 and the functions that expand them (one descriptor per event).
// The event descriptor is passed by value and is empty: callers leave its register unset.
#include "p5_panorama_buttons.h"

namespace panorama {

// guess: name. Sends an event to a panel at once, unless nothing listens for its type; returns the engine's result.
template <typename EVENT, typename... ARGS>
bool DispatchEvent(EVENT, IUIPanelClient* pTarget, ARGS... args) {
    if (!UIEngine()->AnyHandlerRegisteredForEvent(EVENT::s_symEvent))
        return false;
    return UIEngine()->DispatchEvent(EVENT::MakeEvent(pTarget, args...));
}

// guess: name. Queues an event for a panel, unless nothing listens for its type.
template <typename EVENT, typename... ARGS>
void DispatchEventAsync(float flDelay, EVENT, IUIPanelClient* pTarget, ARGS... args) {
    if (UIEngine()->AnyHandlerRegisteredForEvent(EVENT::s_symEvent))
        UIEngine()->DispatchEventAsync(flDelay, EVENT::MakeEvent(pTarget, args...));
}

} // namespace panorama

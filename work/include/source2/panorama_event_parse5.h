#pragma once
// src: client.dll:0x134ba0 (five arguments), 0x133950 (six): the longer members of the CreateEventFromString family in
//      panorama_event_parse.h, for events that are not panel events (CUIEvent5, CUIEvent6).
#include "panorama_event_parse.h"

namespace panorama {

// Arguments without a text form (panel pointers, item definition indices): the parser of such an event always fails.
// src: client.dll:0x1349c0, 0x139b20, 0x1e68f0. guess: written as the fallback of the ParseEventArg overloads
template <typename T>
inline bool ParseEventArg(T*, IUIPanel*, const char*, const char**) {
    return false;
}

// guess: name. CreateEventFromString body of a five-argument event.
template <class TEvent, typename T0, typename T1, typename T2, typename T3, typename T4>
inline IUIEvent* CreateEvent5FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    T0 arg0;
    if (!ParseEventArg(&arg0, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T1 arg1;
    if (!ParseEventArg(&arg1, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T2 arg2;
    if (!ParseEventArg(&arg2, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T3 arg3;
    if (!ParseEventArg(&arg3, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T4 arg4;
    if (!ParseEventArg(&arg4, pPanel, pchEvent, &pchEvent))
        return nullptr;
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr, arg0, arg1, arg2, arg3, arg4);
    UIEventFree(arg0);
    UIEventFree(arg1);
    UIEventFree(arg2);
    UIEventFree(arg3);
    UIEventFree(arg4);
    return pEvent;
}

// guess: name. Same body for a six-argument event.
template <class TEvent, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
inline IUIEvent* CreateEvent6FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    T0 arg0;
    if (!ParseEventArg(&arg0, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T1 arg1;
    if (!ParseEventArg(&arg1, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T2 arg2;
    if (!ParseEventArg(&arg2, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T3 arg3;
    if (!ParseEventArg(&arg3, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T4 arg4;
    if (!ParseEventArg(&arg4, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T5 arg5;
    if (!ParseEventArg(&arg5, pPanel, pchEvent, &pchEvent))
        return nullptr;
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr, arg0, arg1, arg2, arg3, arg4, arg5);
    UIEventFree(arg0);
    UIEventFree(arg1);
    UIEventFree(arg2);
    UIEventFree(arg3);
    UIEventFree(arg4);
    UIEventFree(arg5);
    return pEvent;
}

} // namespace panorama

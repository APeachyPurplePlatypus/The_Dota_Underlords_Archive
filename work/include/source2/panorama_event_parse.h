#pragma once
// Panorama event-from-string parsing: the per-type argument parsers of panorama.lib and the body shared by the
// two-argument panel events' CreateEventFromString (one instantiation per event; client.dll 0xb1c000..0xb2c000,
// reached through 5-byte jmp thunks handed to the event registration, e.g. client.dll:0x066500 registers
// "CopyStringToClipboard" with thunk 0xb20d10 -> 0xb1da20).
// src: work/notes/client.dll-0xb1da20.md (w251), work/notes/client.dll-panorama-callee-families-w179.md.
// Owner: i10b (work/notes/shared-header-changes.md).

#include "panorama_event.h"
#include "panorama/panel2d.h"

namespace panorama {

// guess: name ParseEventArg (one out-of-line overload per argument type; each skips separators, parses one argument
// from pchText and returns the continuation through ppchEnd).
bool ParseEventArg(int* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd);         // src: client.dll:0xaf4530
bool ParseEventArg(float* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd);       // src: client.dll:0xaf45d0
bool ParseEventArg(IUIEvent** ppOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd);  // src: client.dll:0xaf4670
bool ParseEventArg(const char** ppOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd); // src: client.dll:0xaf47f0 (heap copy, released with UIEventFree)
bool ParseEventArg(bool* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd);        // src: client.dll:0xaf4bd0
bool ParseEventArg(unsigned char* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd); // src: client.dll:0xaf4490 (recorded body: work/src/client.dll/0xaf4490_panorama_ParseEventArg.cpp)
bool ParseEventArg(uint64_t* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd);    // src: client.dll:0xaf4b30 (same recorded source)
// Folded overload (coordinator ruling 2026-11-29 on linker-folded identical bodies): events with an `unsigned int`
// argument (RTTI .?AV?$CUIEvent1@I@panorama@@) call client.dll:0xaf4530, the address recorded under the `int*` overload;
// the two bodies are identical code and the linker kept one copy.
bool ParseEventArg(unsigned int* pOut, IUIPanel* pPanel, const char* pchText, const char** ppchEnd); // src: client.dll:0xaf4530 (alias of the int* overload)

// guess: name. End of the argument list: optional whitespace, then an optional ')'.
inline bool ParseEventEnd(const char* pch, const char** ppchEnd) {
    while (*pch && *pch != ')') {
        switch (*pch) {
        case ' ':
        case '\t':
        case '\r':
        case '\n':
        case '\v':
        case '\f':
            ++pch;
            break;
        default:
            return false;
        }
    }
    if (*pch == ')')
        ++pch;
    *ppchEnd = pch;
    return true;
}

// guess: name. CreateEventFromString body of a one-argument event (panel event or plain event: TEvent::MakeEvent
// builds a CUIPanelEvent1 or a CUIEvent1).  TEvent supplies
//   static IUIEvent* MakeEvent(IUIPanelClient* pTarget, T0 a0);
// (p1: panorama.lib 0xb07410 SetImageSource and ten more, game-range 0xe9070 DACShowEquipDialog and five more.)
template <class TEvent, typename T0>
inline IUIEvent* CreateEvent1FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    T0 arg0;
    if (!ParseEventArg(&arg0, pPanel, pchEvent, &pchEvent))
        return nullptr;
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr, arg0);
    UIEventFree(arg0);
    return pEvent;
}

// In the bodies for two and more arguments each argument is made right before it is parsed: client.dll:0x1349c0 and 0x1345a0 zero
// their PlayerSlot_t arguments after the preceding parser call.

// guess: name. CreateEventFromString body of a two-argument panel event. TEvent supplies
//   static IUIEvent* MakeEvent(IUIPanelClient* pTarget, T0 a0, T1 a1);
template <class TEvent, typename T0, typename T1>
inline IUIEvent* CreatePanelEvent2FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    T0 arg0;
    if (!ParseEventArg(&arg0, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T1 arg1;
    if (!ParseEventArg(&arg1, pPanel, pchEvent, &pchEvent))
        return nullptr;
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr, arg0, arg1);
    UIEventFree(arg0);
    UIEventFree(arg1);
    return pEvent;
}

// guess: name. Same body for a two-argument event that is not a panel event (TEvent::MakeEvent builds a CUIEvent2).
template <class TEvent, typename T0, typename T1>
inline IUIEvent* CreateEvent2FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    T0 arg0;
    if (!ParseEventArg(&arg0, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T1 arg1;
    if (!ParseEventArg(&arg1, pPanel, pchEvent, &pchEvent))
        return nullptr;
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr, arg0, arg1);
    UIEventFree(arg0);
    UIEventFree(arg1);
    return pEvent;
}

// guess: name. CreateEventFromString body of a three-argument panel event.
template <class TEvent, typename T0, typename T1, typename T2>
inline IUIEvent* CreatePanelEvent3FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    T0 arg0;
    if (!ParseEventArg(&arg0, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T1 arg1;
    if (!ParseEventArg(&arg1, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T2 arg2;
    if (!ParseEventArg(&arg2, pPanel, pchEvent, &pchEvent))
        return nullptr;
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr, arg0, arg1, arg2);
    UIEventFree(arg0);
    UIEventFree(arg1);
    UIEventFree(arg2);
    return pEvent;
}

// guess: name. Same body for a three-argument event that is not a panel event (p11).
template <class TEvent, typename T0, typename T1, typename T2>
inline IUIEvent* CreateEvent3FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    T0 arg0;
    if (!ParseEventArg(&arg0, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T1 arg1;
    if (!ParseEventArg(&arg1, pPanel, pchEvent, &pchEvent))
        return nullptr;
    T2 arg2;
    if (!ParseEventArg(&arg2, pPanel, pchEvent, &pchEvent))
        return nullptr;
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr, arg0, arg1, arg2);
    UIEventFree(arg0);
    UIEventFree(arg1);
    UIEventFree(arg2);
    return pEvent;
}

// guess: name. CreateEventFromString body of a four-argument panel event (p11).
template <class TEvent, typename T0, typename T1, typename T2, typename T3>
inline IUIEvent* CreatePanelEvent4FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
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
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr, arg0, arg1, arg2, arg3);
    UIEventFree(arg0);
    UIEventFree(arg1);
    UIEventFree(arg2);
    UIEventFree(arg3);
    return pEvent;
}

// guess: name. Same body for a four-argument event that is not a panel event (p11).
template <class TEvent, typename T0, typename T1, typename T2, typename T3>
inline IUIEvent* CreateEvent4FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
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
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr, arg0, arg1, arg2, arg3);
    UIEventFree(arg0);
    UIEventFree(arg1);
    UIEventFree(arg2);
    UIEventFree(arg3);
    return pEvent;
}

// guess: name. CreateEventFromString body of a five-argument panel event (p11).
template <class TEvent, typename T0, typename T1, typename T2, typename T3, typename T4>
inline IUIEvent* CreatePanelEvent5FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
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

} // namespace panorama

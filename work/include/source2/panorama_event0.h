#pragma once
// Panorama events without arguments: one class per event with its type static, the factory and the parser that the event
// registration (client.dll:0xaf5a50) takes together with the name string.
// src: RTTI .?AVCUIEvent0@panorama@@, .?AVCUIPanelEvent0@panorama@@; class shape as in the recorded events with arguments
//      (0x073eb0_ClientUIStateChanged_MakeEvent.cpp). guess: macro names after the public panorama headers.
#include "panorama_event_arglist.h"
#include "panorama_event_parse.h"

namespace panorama {

// guess: name. CreateEventFromString body of an event without arguments.
template <class TEvent>
inline IUIEvent* CreateEvent0FromString(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) {
    if (!ParseEventEnd(pchEvent, &pchEvent))
        return nullptr;
    *ppchEventEnd = pchEvent;

    IUIEvent* pEvent = TEvent::MakeEvent(pPanel ? pPanel->ClientPtr() : nullptr);
    return pEvent;
}

// guess: name. The argument list text of an event without arguments (client.dll:0x92100, one copy for all of them).
inline CUtlString BuildEventArgList0(const char* pszArgNames) { return FormatUIEventArgTypes(nullptr, 0, pszArgNames); }

// The type static of an event is registered by its own constructor (client.dll:0xaf5a50, 1,166 dynamic initializers call it with
// the static as `this`). guess: the class name; the constructor may belong to CUIEventType itself.
struct CRegisteredUIEventType : CUIEventType {
    typedef IUIEvent* (*ParseEvent_t)(IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd);
    typedef CUtlString (*BuildArgList_t)(const char* pszArgNames);
    typedef IUIEvent* (*MakeEvent0_t)(IUIPanelClient* pTarget);

    // guess: parameter names
    CRegisteredUIEventType(const char* pchName, int cParams, bool bPanelEvent, ParseEvent_t pfnParse, BuildArgList_t pfnArgList,
                           MakeEvent0_t pfnMake0, void* pfnMake1, void* pfnMake2, const char* pchParams, const char* pchDescription,
                           bool bUnk); // src: client.dll:0xaf5a50
};
static_assert(sizeof(CRegisteredUIEventType) == sizeof(CUIEventType), "the registration adds no data");

} // namespace panorama

// The factory is part of the class (inline): the parser contains it, and the registration takes its address.
#define DECLARE_UI_EVENT0(name, eventclass)                                                                                 \
    class name {                                                                                                            \
    public:                                                                                                                 \
        static const char* s_pchEvent;                                                                                      \
        static panorama::CRegisteredUIEventType s_EventType;                                                                \
        static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {                                           \
            return new panorama::eventclass(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);                           \
        }                                                                                                                   \
        static panorama::IUIEvent* CreateEventFromString(panorama::IUIPanel* pPanel, const char* pchEvent, const char** ppchEventEnd) { \
            return panorama::CreateEvent0FromString<name>(pPanel, pchEvent, ppchEventEnd);                                  \
        }                                                                                                                   \
    };

// Game events pass the name as a literal, events of panorama.lib through a static of the class (client.dll:0x2dd0, 0x655e0).
#define DEFINE_UI_EVENT0(name, bPanelEvent, parameters, description)                                                        \
    panorama::CRegisteredUIEventType name::s_EventType(#name, 0, bPanelEvent, &name::CreateEventFromString,                 \
        &panorama::BuildEventArgList0, &name::MakeEvent, nullptr, nullptr, parameters, description, false);

#define DEFINE_PANORAMA_EVENT0(name, bPanelEvent, parameters, description)                                                  \
    panorama::CRegisteredUIEventType name::s_EventType(name::s_pchEvent, 0, bPanelEvent, &name::CreateEventFromString,      \
        &panorama::BuildEventArgList0, &name::MakeEvent, nullptr, nullptr, parameters, description, false);

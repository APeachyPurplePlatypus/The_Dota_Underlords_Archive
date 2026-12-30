#pragma once

#include "source2/panorama/iuiengine.h"
#include "source2/panorama_event0.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlsymbol.h"

namespace panorama {

// src: guess - client.dll:0xaf5a50 selects one of three maker signatures.
class UIEventFactory {
public:
    int m_nParams;
    bool m_bPanelEvent;
    uint8_t m_nMakerKind;
    union {
        CRegisteredUIEventType::MakeEvent0_t m_pfnMake0;
        void* m_pfnMake1;
        void* m_pfnMake2;
    };
    CRegisteredUIEventType::ParseEvent_t m_pfnParse;
    CRegisteredUIEventType::BuildArgList_t m_pfnArgList;
    const char* m_pchParams;
    const char* m_pchDescription;
    bool m_bRegistrationFlag;
};
static_assert(offsetof(UIEventFactory, m_pfnMake0) == 0x08, "offsetof(UIEventFactory, m_pfnMake0) == 0x08");
static_assert(offsetof(UIEventFactory, m_bRegistrationFlag) == 0x30, "offsetof(UIEventFactory, m_bRegistrationFlag) == 0x30");
static_assert(sizeof(UIEventFactory) == 0x38, "sizeof(UIEventFactory) == 0x38");

// src: guess - client.dll:0xaf5860 writes the interned ID to the event's static type.
struct UIEventRegistration {
    UIEventFactory m_Factory;
    CRegisteredUIEventType* m_pType;
};
static_assert(offsetof(UIEventRegistration, m_pType) == 0x38, "offsetof(UIEventRegistration, m_pType) == 0x38");
static_assert(sizeof(UIEventRegistration) == 0x40, "sizeof(UIEventRegistration) == 0x40");

inline auto& UIEventRegistry() {
    static CUtlMap<CUtlSymbol, UIEventRegistration, int, CDefLess<CUtlSymbol>> events;
    return events;
}

void RegisterUIEvents(IUIEngine* pEngine);

} // namespace panorama

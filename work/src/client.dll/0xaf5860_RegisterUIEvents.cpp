#include "source2/panorama/event_registry.h"

namespace panorama {

// src: guess - client.dll:0xaf5860 registers each factory at IUIEngine slot 134.
void RegisterUIEvents(IUIEngine* pEngine) {
    auto& events = UIEventRegistry();
    FOR_EACH_MAP_FAST(events, i) {
        UIEventRegistration registration = events[i];
        const CPanoramaSymbol eventName(events.Key(i).String());
        CPanoramaSymbol registeredName = eventName;
        registration.m_pType->m_nValue = eventName.m_nId;
        pEngine->RegisterEventWithEngine(registeredName, registration.m_Factory);
    }
}

} // namespace panorama

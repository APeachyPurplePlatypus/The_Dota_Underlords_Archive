// src: RTTI - CEventDataCache secondary vtable at client.dll:0xd1d530.
#include "source2/client_event_data_cache.h"
#include "source2/client_server_voice_handler.h"

void CEventDataCache::GamePreShutdown(const EventGamePreShutdown_t& msg) {
    void* eventId = g_AppShutdownEvent.GetEventId();
    VoiceHandlerDelegate_t delegate;
    delegate.m_pfnHandler = static_cast<void*>(&DispatchOnAppShutdown);
    delegate.m_pObject = GetEventDelegateTarget(this);
    VoiceEventDispatcher_Unregister(g_pVoiceEventHost->GetEventDispatcher(), delegate, eventId);
}

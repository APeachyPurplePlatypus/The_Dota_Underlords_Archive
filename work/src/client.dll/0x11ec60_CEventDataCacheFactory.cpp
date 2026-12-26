// src: RTTI CGameSystemStaticFactory<CEventDataCache, CEventDataCache>, client.dll:0xd1b140 slot 3.
// src: guess - CreateGameSystem follows the reallocating factory's naming.
#include "source2/client_event_data_cache.h"
#include "source2/gamesystem_static_factory.h"

template <>
IGameSystem* CGameSystemStaticFactory<CEventDataCache, CEventDataCache>::CreateGameSystem() {
    // Slot 35 receives the complete cache address. Only the receiver and
    // the returned interface are adjusted to the secondary base at +0x48.
    m_pStaticSystem->SetGameSystemGlobal(reinterpret_cast<IGameSystem*>(m_pStaticSystem));
    return m_pStaticSystem;
}

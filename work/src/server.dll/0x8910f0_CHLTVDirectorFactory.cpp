// src: RTTI CGameSystemStaticFactory<CHLTVDirector, CHLTVDirector>, server.dll:0xf315b8 slot 3.
// src: guess - CreateGameSystem follows the reallocating factory's naming.
#include "source2/server_hltvdirector.h"
#include "source2/gamesystem_static_factory.h"

template <>
IGameSystem* CGameSystemStaticFactory<CHLTVDirector, CHLTVDirector>::CreateGameSystem() {
    // Slot 35 takes the complete object address as an opaque global value.
    // Only the receiver and the returned interface point to the +0x10 base.
    m_pStaticSystem->SetGameSystemGlobal(reinterpret_cast<IGameSystem*>(m_pStaticSystem));
    return m_pStaticSystem;
}

// src: RTTI .?AVCLagCompensationManager@@ (vtable server.dll:0xf5e030, slot 38: scalar deleting destructor);
//      public Source SDK player_lagcompensation.cpp (file-static manager object)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_lag_compensation.h"

CLagCompensationManager g_LagCompensationManager; // src: server.dll:0x11f9aa8

// server.dll:0x8f6e70 (355 B). Not matched yet: the size of EntityLagData and the shipped tree walk are open.
void CLagCompensationManager::RemoveAllLagData() {
    for (uint16_t i = m_CompensatedEntities.FirstInorder(); i != m_CompensatedEntities.InvalidIndex();
         i = m_CompensatedEntities.NextInorder(i)) {
        delete m_CompensatedEntities[i];
    }
    m_CompensatedEntities.Purge();
}

// slots 2 and 4: server.dll:0x8f6e60 (one folded body)
void CLagCompensationManager::Shutdown() {
    RemoveAllLagData();
}

void CLagCompensationManager::GameShutdown(const EventGameShutdown_t& msg) {
    RemoveAllLagData();
}

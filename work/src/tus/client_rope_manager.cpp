// src: client.dll; public SDK game/client/c_rope.cpp (CRopeManager). Area game.
#include "source2/client_rope_manager.h"

// client.dll:0x7ff9b0; CUtlVector<RopeRenderData_t>::Purge is client.dll:0x812970
CRopeManager::~CRopeManager() {
    m_aRenderCache.Purge();
}

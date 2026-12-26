// src: RTTI (.?AVCBodyGameSystem@@);
//      disasm server.dll:0x3e6b30 (71 B) / 0x3e6b80 (71 B), client.dll:0x2a9840 / 0x2a9890.

#include "source2/body_game_system.h"

void CBodyGameSystem::GameInit(const EventGameInit_t& msg) {
    if (g_pBodyResourceManager->IsActive()) {
        g_pBodyServiceManager->RegisterListener(this);
    }
}

void CBodyGameSystem::GameShutdown(const EventGameShutdown_t& msg) {
    if (g_pBodyResourceManager->IsActive()) {
        g_pBodyServiceManager->UnregisterListener(this);
    }
}

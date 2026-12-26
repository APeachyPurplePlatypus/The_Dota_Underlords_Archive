// src: RTTI - CCharacterDecalSystem, client.dll vtable 0xd79b48, slot 3.
// src: guess - GameInit creates the state released by GameShutdown.
#include "../../include/source2/client_character_decal_system.h"

void CCharacterDecalSystem::GameInit(const EventGameInit_t& msg) {
    if (!m_pDecalState)
        m_pDecalState = g_pCharDecalRenderSystem->CreateDecalState();
}

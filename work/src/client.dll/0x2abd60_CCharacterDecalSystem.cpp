// src: RTTI (.?AVCCharacterDecalSystem@@ in client.dll:0x2abd60, 0x2abe20)
// Reconstructed Source 2 CCharacterDecalSystem methods: ~CCharacterDecalSystem, GameShutdown.

#include "../../include/source2/client_character_decal_system.h"

// client.dll:0x2abd60 (132 B)
CCharacterDecalSystem::~CCharacterDecalSystem() {}

// client.dll:0x2abe20 (89 B)
void CCharacterDecalSystem::GameShutdown(const EventGameShutdown_t& msg) {
    StopListeningForAllEvents();
    if (m_pDecalState) {
        g_pCharDecalRenderSystem->DestroyDecalState(m_pDecalState);
        m_pDecalState = nullptr;
    }
}

// src: str "CharacterDecalSystem" (CGameSystemStaticFactory record client.dll:0x10ab858, whose actual-global
// field 0x10ab870 points at the instance 0x10ab828); atexit destructor client.dll:0xc731d0 (106 B).
// guess: global name g_CharacterDecalSystem (from the factory string).
CCharacterDecalSystem g_CharacterDecalSystem;

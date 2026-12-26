// src: RTTI (.?AVCDecalGameSystem@@ in client.dll:0x83dcf0)
// Reconstructed CDecalGameSystem::LoopShutdown.

#include "../../include/source2/client_decal_game_system.h"

void CDecalGameSystem::LoopShutdown() {
    if (m_pManifest) {
        m_pManifest->Release();
        m_pManifest = nullptr;
    }
}

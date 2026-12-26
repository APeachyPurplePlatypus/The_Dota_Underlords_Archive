// src: RTTI (.?AVCBaseCameraManager@@ vtable 0xe834b0 & .?AVCDACCameraManager@@ vtable 0xe2f638, slot 39 / +0x138)
//      imp:tier0.dll!g_pMemAlloc; CGameEventListener::StopListeningForAllEvents (gameeventlistener.h).
// Reconstructed Source 2 CBaseCameraManager::OnGameDeactivate (client.dll:0x63b270, 184 B, 5 chunks).
// Compiler: MSVC 14.29.30148 (`--profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "source2/client_dac_camera_manager.h"

// src: guess - CBaseCameraManager slot 39 (+0x138), symmetric with OnGameActivate (slot 38): shut down game message
//      hooks (+0x50), clear m_bTransitioning (+0x38), and stop listening for all game events.
// client.dll:0x63b270 (184 B, 5 chunks)
void CBaseCameraManager::OnGameDeactivate() {
    m_MessageHooks.Shutdown();
    m_bTransitioning = false;
    StopListeningForAllEvents();
}

// src: RTTI (.?AVCViewportClientSystem@@ in client.dll:0x8aa930)
// Reconstructed CViewportClientSystem::Init.

#include "../../include/source2/client_viewport_client_system.h"

bool CViewportClientSystem::Init() {
    g_pViewportClientMode->InitViewport(0);
    return true;
}

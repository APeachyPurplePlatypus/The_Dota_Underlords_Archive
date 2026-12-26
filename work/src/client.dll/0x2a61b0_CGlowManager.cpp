// src: RTTI (.?AVCGlowManager@@ in client.dll:0x2a61b0)
// Reconstructed CGlowManager::Shutdown.

#include "../../include/source2/client_glow_manager.h"

void CGlowManager::Shutdown() {
    m_vecGlowObjects.Purge();
}

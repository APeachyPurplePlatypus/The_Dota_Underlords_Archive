// src: RTTI (.?AVCEnvCubemapFogSystem@@ in client.dll:0x272650)
// Reconstructed CEnvCubemapFogSystem::Shutdown.

#include "../../include/source2/client_env_cubemap_fog_system.h"

void CEnvCubemapFogSystem::Shutdown() {
    StopListeningForAllEvents();
    m_hCubemap.Clear();
}

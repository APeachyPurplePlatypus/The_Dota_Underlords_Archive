// src: RTTI (.?AVCImpactEffectsManager@@ in client.dll:0x850a50)
// Reconstructed CImpactEffectsManager::Shutdown.
// Calls the out-of-line sized operator delete (client.dll:0xacbeb0).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_impact_effects_manager.h"

void CImpactEffectsManager::Shutdown() {
    delete m_pData;
    m_pData = nullptr;
}

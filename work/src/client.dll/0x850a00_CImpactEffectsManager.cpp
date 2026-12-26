// src: RTTI (.?AVCImpactEffectsManager@@ in client.dll:0x850a00)
// Reconstructed CImpactEffectsManager::Init.

#include "../../include/source2/client_impact_effects_manager.h"

bool CImpactEffectsManager::Init() {
    m_pData = new CImpactEffectsData();
    return true;
}

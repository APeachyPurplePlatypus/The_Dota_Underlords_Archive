// src: RTTI (.?AVC_EnvVolumetricFogController@@ in client.dll:0x288cf0)
// Reconstructed C_EnvVolumetricFogController methods: UpdateOnRemove.

#include "../../include/source2/client_env_volumetric_fog.h"

void C_EnvVolumetricFogController::UpdateOnRemove() {
    VolFog_BaseEntityUpdateOnRemove(this);
    if (g_pVolumetricFogManager && g_pVolumetricFogManager->m_pActive == this) {
        g_pVolumetricFogManager->m_pActive = nullptr;
    }
}

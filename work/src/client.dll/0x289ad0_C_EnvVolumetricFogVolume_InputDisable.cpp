// src: C_EnvVolumetricFogVolume data description client.dll:0x2895e0 ("InputDisable" / "Disable"); schema m_bActive +0x4d8
#include "../../include/source2/client_env_volumetric_fog_volume.h"

enum { EF_NODRAW = 0x020 }; // public Source SDK const.h

// client.dll:0x289ad0 (83 B)
void C_EnvVolumetricFogVolume::InputDisable(inputdata_t& inputdata) {
    AddEffects(EF_NODRAW);
    if (m_bActive) {
        m_bActive = false;
    }
}

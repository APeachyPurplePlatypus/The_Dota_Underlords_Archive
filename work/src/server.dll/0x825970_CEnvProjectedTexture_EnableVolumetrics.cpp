// src: RTTI CEnvProjectedTexture; schema (m_bVolumetric +0x660, m_flNoiseStrength +0x664, m_nNumPlanes +0x66c, m_flPlaneOffset +0x670, m_flVolumetricIntensity +0x674)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast (area recipe flags).
// guess: method name and argument order (VScript-style setter of the volumetric light settings).
// The networked fields are CNetworkVarBase wrappers (include/w145_netvar.h); the shipped call order (this reloaded before the
// constants) only appears when the owner pointer is derived inside the wrapper.
#include "include/w145_projtex.h"

// server.dll:0x825970 (299 B)
void CEnvProjectedTexture::EnableVolumetrics(bool bVolumetric, float flVolumetricIntensity, float flNoiseStrength, int32_t nNumPlanes, float flPlaneOffset) {
    m_bVolumetric.Set(bVolumetric);
    if (bVolumetric) {
        m_flVolumetricIntensity.Set(flVolumetricIntensity);
        m_flNoiseStrength.Set(flNoiseStrength);
        m_nNumPlanes.Set(nNumPlanes);
        m_flPlaneOffset.Set(flPlaneOffset);
    }
}

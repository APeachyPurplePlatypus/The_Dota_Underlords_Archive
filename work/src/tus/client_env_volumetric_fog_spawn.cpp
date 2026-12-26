// src: RTTI .?AVC_EnvVolumetricFogController@@ (slot 7 of its entity instance vtable), schema C_EnvVolumetricFogController.
// Build scope: /GL link of this source alone. Compiled without /GL it is 403 B: the pointer g_pClientGlobalVars is read again after
// each callback instead of being kept in a second register. The writer of the pointer (SetGlobals) makes no difference here.
#include "source2/client_env_volumetric_fog.h"

extern void VolumetricFog_EntityInstanceSpawn(CEntityInstance* pEnt, CEntityKeyValues* pKV); // src: client.dll:0xa69540 guess: name

static inline void AssignNetworkFloat(float& field, float value) {
    if (field != value) {
        field = value;
    }
}

// client.dll:0x2884c0 (419 B)
void C_EnvVolumetricFogController::OnSpawn(CEntityKeyValues* pKV) {
    VolumetricFog_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
    AssignNetworkFloat(m_flDefaultScattering, m_flScattering);
    AssignNetworkFloat(m_flDefaultAnisotropy, m_flAnisotropy);
    AssignNetworkFloat(m_flDefaultDrawDistance, m_flDrawDistance);
    bool bActive = !m_bStartDisabled;
    if (m_bActive != bActive) {
        m_bActive = bActive;
    }
    AssignNetworkFloat(m_flStartScatterTime, ReadClientCurTime() - m_flFadeSpeed);
    AssignNetworkFloat(m_flStartAnisoTime, ReadClientCurTime() - m_flFadeSpeed);
    AssignNetworkFloat(m_flStartDrawDistanceTime, ReadClientCurTime() - m_flFadeSpeed);
}

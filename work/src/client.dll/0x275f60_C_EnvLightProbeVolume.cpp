// src: RTTI (.?AVC_EnvLightProbeVolume@@ in client.dll:0x275f60)
// Reconstructed C_EnvLightProbeVolume methods: OnSpawn.

#include "../../include/source2/client_env_light_probe_volume.h"

void C_EnvLightProbeVolume::OnSpawn(CEntityKeyValues* pKV) {
    LightProbe_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
    bool bEnabled = !m_bStartDisabled;
    if (m_bEnabled != bEnabled) {
        m_bEnabled = bEnabled;
    }
}

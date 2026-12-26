// src: RTTI (.?AVC_EnvCubemapFog@@ in client.dll:0x2727d0)
// Reconstructed C_EnvCubemapFog methods: OnSpawn.

#include "../../include/source2/client_env_cubemap_fog.h"

void C_EnvCubemapFog::OnSpawn(CEntityKeyValues* pKV) {
    CubemapFog_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
    bool bActive = !m_bStartDisabled;
    if (m_bActive != bActive) {
        m_bActive = bActive;
    }
}

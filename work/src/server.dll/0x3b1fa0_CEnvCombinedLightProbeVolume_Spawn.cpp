// src: RTTI CEnvCombinedLightProbeVolume, slot 7 calls CBaseEntity::Spawn (server.dll:0x7d94a0).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_env_combined_light_probe_volume.h"

void CEnvCombinedLightProbeVolume::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseEntity::Spawn(pKeyValues);
    m_bEnabled = !m_bStartDisabled;
    constexpr uint8_t fullIntensity = 255;
    const Color white(fullIntensity, fullIntensity, fullIntensity, fullIntensity);
    uint32_t packedColor;
    memcpy(&packedColor, &white, sizeof(packedColor));
    m_Color = packedColor;
    constexpr float defaultBrightness = 1.0f;
    m_flBrightness = defaultBrightness;
}

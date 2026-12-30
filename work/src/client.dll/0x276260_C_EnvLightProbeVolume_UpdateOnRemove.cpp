// src: RTTI C_EnvLightProbeVolume, C_BaseEntity slot 10 (client.dll:0x276260)
#include "source2/client_env_light_probe_volume.h"
#include "source2/light_query_records.h"

void C_EnvLightProbeVolume::UpdateOnRemove() {
    C_BaseEntity::UpdateOnRemove();
    g_pSceneSystem->DeleteSceneObject(m_pSceneLightProbeObject);
    m_pSceneLightProbeObject = nullptr;
    g_pLightProbeManager->RemoveVolume(this);
}

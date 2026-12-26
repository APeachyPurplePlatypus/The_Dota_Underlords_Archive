// src: RTTI (.?AVC_SceneEntity@@ in client.dll:0x803e20, 0x804dd0, 0x806c10)
// Reconstructed C_SceneEntity methods.

#include "../../include/source2/client_scene_entity.h"
#include "../../include/source2/server_entities.h" // CGlobalVarsBase

void C_SceneEntity::UpdateOnRemove() {
    ClearScene();
    SceneEntity_BaseUpdateOnRemove(this);
}

void C_SceneEntity::OnDataChanged(int32_t updateType) {
    if (SceneEntity_CheckDataChanged(this, updateType, &m_DataChangeEventRef)) {
        OnDataChangedNotify(updateType);
    }
    if (updateType == 0) {
        m_flFirstReceivedTime = g_pSceneEngineClient->GetLastTimeStamp();
        OnFirstReceived();
    }
    m_bWasPlaying = m_bIsPlayingBack;
    m_bAnimTimeChanged = false;
    m_bSimulationTimeChanged = false;
}

bool C_SceneEntity::ThinkClientScene() {
    if (m_bClientOnly && m_pScene && m_bIsPlayingBack && !m_bPaused) {
        m_pScene->Think(m_flCurrentTime);
        m_flCurrentTime += g_pSceneGlobalVars->m_flFrameTime;
    }
    return m_bClientOnly;
}

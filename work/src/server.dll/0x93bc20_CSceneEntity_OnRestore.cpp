// src: public Source SDK game/server/sceneentity.cpp CSceneEntity::OnRestore; RTTI .?AVCSceneEntity@@ slot 17.
#include "source2/choreo_scene.h"
#include "source2/precache_network_tables_g12.h"
#include "source2/server_entities.h"

#define SCENE_THINK_INTERVAL 0.001 // FIXME: make scene's think in concert with their npc's (public SDK comment)
#define SCENE_MIN_PITCH 0.25f
#define SCENE_MAX_PITCH 2.5f

extern INetworkStringTable* g_pStringTableClientSideChoreoScenes; // src: server.dll:0x12b3888
CChoreoScene* LoadScene(const char* filename, IChoreoEventCallback* pCallback); // src: server.dll:0x940b30

inline bool CSceneEntity::ShouldNetwork() const {
    if (m_bMultiplayer) {
        if (m_pScene &&
            (m_pScene->HasEventsOfType(CChoreoEvent::FLEXANIMATION) || m_pScene->HasEventsOfType(CChoreoEvent::EXPRESSION) ||
             m_pScene->HasEventsOfType(CChoreoEvent::GESTURE) || m_pScene->HasEventsOfType(CChoreoEvent::SEQUENCE))) {
            return true;
        }
    } else {
        if (m_pScene &&
            (m_pScene->HasEventsOfType(CChoreoEvent::FLEXANIMATION) || m_pScene->HasEventsOfType(CChoreoEvent::EXPRESSION))) {
            return true;
        }
    }

    return false;
}

inline void CSceneEntity::SetRestoring(bool bRestoring) {
    m_bRestoring = bRestoring;
    if (m_pScene)
        m_pScene->SetRestoring(bRestoring);
}

inline void CSceneEntity::SetCurrentTime(float t, bool forceClientSync) {
    m_flCurrentTime = t;
    if (forceClientSync)
        m_flForceClientTime = t;
}

// server.dll:0x93bc20 (848 B)
void CSceneEntity::OnRestore() {
    CPointEntity::OnRestore();

    // Fix saved games that have their pitch set to zero
    if (m_fPitch < SCENE_MIN_PITCH || m_fPitch > SCENE_MAX_PITCH)
        m_fPitch = 1.0f;

    if (!m_bIsPlayingBack)
        return;

    if (!m_pScene) {
        m_pScene = LoadScene(m_iszSceneFile.String(), this);
        if (!m_pScene) {
            m_bSceneMissing = true;
            return;
        }

        OnLoaded();

        if (ShouldNetwork())
            m_nSceneStringIndex = g_pStringTableClientSideChoreoScenes->AddString(true, m_iszSceneFile.String());

        UpdateTransmitState();
    }

    m_bSceneMissing = false;

    int i;
    for (i = 0; i < m_pScene->GetNumActors(); i++) {
        CBaseFlex* pTestActor = FindNamedActor(i);
        if (!pTestActor)
            continue;

        if (!pTestActor->MyCombatCharacterPointer())
            continue;

        pTestActor->StartChoreoScene(m_pScene);
    }

    float dt = SCENE_THINK_INTERVAL;

    bool paused = m_bPaused;

    m_bPaused = false;

    // roll back slightly so that pause events still trigger
    m_pScene->ResetSimulation(true, m_flCurrentTime - SCENE_THINK_INTERVAL, m_flCurrentTime);
    m_pScene->SetTime(m_flCurrentTime - SCENE_THINK_INTERVAL);

    SetCurrentTime(m_flCurrentTime, true);

    SetRestoring(true);

    DoThink(dt);

    SetRestoring(false);

    if (paused)
        PausePlayback();

    // NetworkProp()->NetworkStateForceUpdate()
    if (m_NetworkTransmitComponent.m_pTransmitProxy && m_NetworkTransmitComponent.m_pTransmitProxy->m_bActive) {
        m_NetworkTransmitComponent.m_bTransmitStateDirty = true;
    } else {
        m_NetworkTransmitComponent.m_nTransmitFlags |= 3;
        m_NetworkTransmitComponent.m_nTransmitStateOwnedCounter = 0;
    }
}

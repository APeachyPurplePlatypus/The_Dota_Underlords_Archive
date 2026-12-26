// src: public Source SDK game/server/sceneentity.cpp CSceneEntity::OnSceneFinished; str "%s : %8.2f:  finished\n".
#include "source2/choreo_scene.h"
#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_flex_expresser.h"
#include "source2/server_multiplayer_player.h"
#include "source2/server_scene_manager.h"

inline void CSceneEntity::SetCurrentTime(float t, bool forceClientSync) {
    m_flCurrentTime = t;
    if (forceClientSync)
        m_flForceClientTime = t;
}

inline bool CSceneEntity::IsPlayingBack() { return m_bIsPlayingBack; }
inline bool CSceneEntity::IsPaused() { return m_bPaused; }

// Purpose: Returns true if the scene involves the specified actor
inline bool CSceneEntity::InvolvesActor(CBaseEntity* pActor) {
    if (!m_pScene)
        return false;

    int i;
    for (i = 0; i < m_pScene->GetNumActors(); i++) {
        CBaseFlex* pTestActor = FindNamedActor(i);
        if (!pTestActor)
            continue;

        if (pTestActor == pActor)
            return true;
    }

    return false;
}

inline void CSceneManager::QueueActorsScenesToResume(CBaseFlex* pActor, bool bInstancedOnly) {
    int c = m_ActiveScenes.Count();
    for (int i = 0; i < c; i++) {
        CSceneEntity* pScene = static_cast<CSceneEntity*>(EntityInstanceFromHandle(g_pEntityList, m_ActiveScenes[i]));
        if (!pScene)
            continue;

        if (pScene->InvolvesActor(pActor) && pScene->IsPlayingBack() && pScene->IsPaused())
            pScene->QueueResumePlayback();
    }
}

inline void CBaseFlex::RemoveChoreoScene(CChoreoScene* scene, bool canceled) {
    m_ActiveChoreoScenes.FindAndRemove(scene);
    m_bUpdateLayerPriorities = true;
}

// server.dll:0x943bd0 (1108 B)
void CSceneEntity::OnSceneFinished(bool canceled, bool fireoutput) {
    if (!m_pScene)
        return;

    ScenePrintf("%s : %8.2f:  finished\n", m_iszSceneFile.String(), m_flCurrentTime);

    // Notify any listeners
    int c = m_hNotifySceneCompletion.Count();
    int i;
    for (i = 0; i < c; i++) {
        CSceneEntity* ent = static_cast<CSceneEntity*>(EntityInstanceFromHandle(g_pEntityList, m_hNotifySceneCompletion[i]));
        if (!ent)
            continue;

        ent->NotifyOfCompletion(this);
    }
    m_hNotifySceneCompletion.RemoveAll();

    // Clear simulation
    m_pScene->ResetSimulation(true, 0.0f, 0.0f);
    m_bIsPlayingBack = false;
    m_bPaused = false;
    SetCurrentTime(0.0f, false);

    // Clear interrupt state if we were interrupted for some reason
    ClearInterrupt();

    if (fireoutput && !m_bCompletedEarly)
        m_OnCompletion.FireOutput(this, this);

    {
        CBaseFlex* pFlex = FindNamedActor(0);
        if (pFlex) {
            CBaseMultiplayerPlayer* pAsPlayer = dynamic_cast<CBaseMultiplayerPlayer*>(pFlex);
            if (pAsPlayer) {
                CMultiplayerExpresser* pExpresser = pAsPlayer->GetExpresser();
                pExpresser->OnSpeechFinished();
            } else if (CFlexExpresser* pAsFlexExpresser = dynamic_cast<CFlexExpresser*>(pFlex)) {
                pAsFlexExpresser->m_pExpresser->OnSpeechFinished();
            }
        }
    }

    // Clear any left over scene events
    ClearSceneEvents(m_pScene, canceled);

    for (i = 0; i < m_pScene->GetNumActors(); i++) {
        CBaseFlex* pTestActor = FindNamedActor(i);
        if (!pTestActor)
            continue;

        pTestActor->RemoveChoreoScene(m_pScene, canceled);

        // If we interrupted the actor's previous scenes, resume them
        if (m_bInterruptedActorsScenes) {
            if (GetSceneManager())
                GetSceneManager()->QueueActorsScenesToResume(pTestActor, false);
        }
    }
}

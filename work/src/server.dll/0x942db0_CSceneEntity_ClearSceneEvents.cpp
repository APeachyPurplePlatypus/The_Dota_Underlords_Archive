// src: public Source SDK game/server/sceneentity.cpp CSceneEntity::ClearSceneEvents; str "%s : %8.2f:  clearing events\n".
#define SOURCE2_NO_GLOBAL_NEW // the shipped code calls the sized delete out of line
#include "source2/choreo_scene.h"
#include "source2/server_entities.h"

// Purpose: Remove all of the scene's events, or every event without a scene
inline void CBaseFlex::ClearSceneEvents(CChoreoScene* scene, bool canceled) {
    for (int i = m_SceneEvents.Count() - 1; i >= 0; i--) {
        CSceneEventInfo* info = m_SceneEvents[i];
        if (scene && info->m_pScene != scene)
            continue;

        ClearSceneEvent(info, false, canceled);
        delete info;
        m_SceneEvents.Remove(i);
    }
}

// server.dll:0x942db0 (537 B)
void CSceneEntity::ClearSceneEvents(CChoreoScene* scene, bool canceled) {
    if (!m_pScene)
        return;

    ScenePrintf("%s : %8.2f:  clearing events\n", m_iszSceneFile.String(), m_flCurrentTime);

    int i;
    for (i = 0; i < m_pScene->GetNumActors(); i++) {
        CBaseFlex* pActor = FindNamedActor(i);
        if (!pActor)
            continue;

        // Clear any existing expressions
        pActor->ClearSceneEvents(scene, canceled);
    }

    // Iterate events and precache necessary resources
    for (i = 0; i < scene->GetNumEvents(); i++) {
        CChoreoEvent* event = scene->GetEvent(i);
        if (!event)
            continue;

        // load any necessary data
        switch (event->GetType()) {
        default:
            break;
        case CChoreoEvent::SUBSCENE: {
            // Only allow a single level of subscenes for now
            if (!scene->IsSubScene()) {
                CChoreoScene* subscene = event->GetSubScene();
                if (subscene)
                    ClearSceneEvents(subscene, canceled);
            }
            break;
        }
        }
    }
}

// src: public Source SDK game/server/sceneentity.cpp CSceneEntity::CheckEvent & baseflex.cpp CBaseFlex::CheckSceneEvent;
//      str "CSceneEntity %s unable to find actor \"%s\"\n";
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log.
#include "source2/choreo_scene.h"
#include "source2/server_entities.h"

extern int LOG_CHOREO; // server.dll:0x1286438

inline bool CBaseFlex::CheckSceneEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) {
    for (int i = 0; i < m_SceneEvents.Count(); i++) {
        CSceneEventInfo* info = m_SceneEvents[i];
        if (info->m_pScene == scene && info->m_pEvent == event) {
            return CheckSceneEventCompletion(info, currenttime, scene, event);
        }
    }
    return true;
}

// server.dll:0x941420 (293 B)
bool CSceneEntity::CheckEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) {
    if (event->GetType() == CChoreoEvent::SUBSCENE) {
        return true;
    }

    CChoreoActor* a = event->GetActor();
    if (!a) {
        return true;
    }

    CBaseFlex* actor = FindNamedActor(a);
    if (!actor) {
        if (LoggingSystem_IsChannelEnabled(LOG_CHOREO, LS_ASSERT)) {
            LoggingSystem_Log(LOG_CHOREO, LS_ASSERT, "CSceneEntity %s unable to find actor \"%s\"\n",
                              m_pEntity->m_name ? m_pEntity->m_name : "", a->GetName());
        }
        return true;
    }

    return actor->CheckSceneEvent(currenttime, scene, event);
}

// src: RTTI .?AVCSceneEntity@@ slot 249; Source SDK game/server/sceneentity.cpp CSceneEntity::DispatchProcessLoop.
#include "source2/choreo_scene.h"
#include "source2/server_entities.h"
#include <stdlib.h>

int ChoreoEvent_GetLoopCount(const CChoreoEvent* pEvent);               // src: server.dll:0x2ddf90
int ChoreoEvent_GetNumLoopsRemaining(const CChoreoEvent* pEvent);       // src: server.dll:0x3e4f30
void ChoreoEvent_SetNumLoopsRemaining(CChoreoEvent* pEvent, int nLoops); // src: server.dll:0x3c6e10
void ChoreoScene_LoopToTime(CChoreoScene* pScene, float flTime);         // src: server.dll:0xb06d70

// src: public Source SDK sceneentity.cpp CSceneEntity::SetCurrentTime
static inline void SceneEntity_SetCurrentTime(CSceneEntity* pScene, float t, bool bForceClientSync) {
    pScene->m_flCurrentTime = t;
    if (bForceClientSync)
        pScene->m_flForceClientTime = t;
}

// server.dll:0x93c290 (187 B)
void CSceneEntity::DispatchProcessLoop(CChoreoScene* scene, CChoreoEvent* event) {
    // Don't restore this event since it's implied in the current "state" of the scene timer, etc.
    if (m_bRestoring)
        return;

    float backtime = (float)atof(event->GetParameters());

    bool process = true;
    int counter = ChoreoEvent_GetLoopCount(event);
    if (counter != -1) {
        int remaining = ChoreoEvent_GetNumLoopsRemaining(event);
        if (remaining <= 0)
            process = false;
        else
            ChoreoEvent_SetNumLoopsRemaining(event, --remaining);
    }

    if (!process)
        return;

    ChoreoScene_LoopToTime(scene, backtime);
    SceneEntity_SetCurrentTime(this, backtime, true);
}

// src: RTTI (.?AVC_SceneEntity@@ in client.dll), schema C_SceneEntity::QueuedEvents_t,
//      public Source SDK c_sceneentity.h C_SceneEntity::QueueStartEvent (client.dll:0x806ec0, 356 B, 7 chunks)

#include "source2/client_scene_entity.h"

// src: public Source SDK c_sceneentity.h (client.dll:0x806ec0, 356 B, 7 chunks)
void C_SceneEntity_QueueStartEvent(C_SceneEntity* pSelf, float starttime, CChoreoScene* scene, CChoreoEvent* event) {
    int c = pSelf->m_QueuedEvents.Count();
    for (int i = 0; i < c; ++i) {
        C_SceneEntity::QueuedEvents_t& qe = pSelf->m_QueuedEvents[i];
        if (qe.scene == scene && qe.event == event)
            return;
    }

    C_SceneEntity::QueuedEvents_t qe;
    qe.starttime = starttime;
    qe.scene = scene;
    qe.event = event;
    pSelf->m_QueuedEvents.AddToTail(qe);
}

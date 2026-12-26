// src: public Source SDK game/server/sceneentity.cpp CSceneEntity::ClearSchedules (its actor loop is gone in this build).
#include "source2/choreo_scene.h"
#include "source2/server_entities.h"

// server.dll:0x942fd0 (152 B)
void CSceneEntity::ClearSchedules(CChoreoScene* scene) {
    if (!m_pScene)
        return;

    // Iterate events and precache necessary resources
    for (int i = 0; i < scene->GetNumEvents(); i++) {
        CChoreoEvent* event = scene->GetEvent(i);
        if (!event)
            continue;

        // load any necessary data
        switch (event->GetType()) {
        default:
            break;
        case CChoreoEvent::SUBSCENE:
            // Only allow a single level of subscenes for now
            if (!scene->IsSubScene()) {
                CChoreoScene* subscene = event->GetSubScene();
                if (subscene)
                    ClearSchedules(subscene);
            }
            break;
        }
    }
}

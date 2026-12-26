// src: RTTI .?AVCSceneEntity@@ slot 255; public Source SDK game/server/sceneentity.cpp CSceneEntity::FindNamedActor(CChoreoActor*).
#include "source2/choreo_scene.h"
#include "source2/server_entities.h"

// server.dll:0x9417b0 (53 B)
CBaseFlex* CSceneEntity::FindNamedActor(CChoreoActor* pChoreoActor) {
    int index = m_pScene->FindActorIndex(pChoreoActor);
    if (index >= 0)
        return FindNamedActor(index);
    return nullptr;
}

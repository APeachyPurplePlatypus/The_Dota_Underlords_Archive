#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_instanced_scene.h"

// src: RTTI - CInstancedSceneEntity slot 218 (server.dll:0x945870).
// src: guess - defer the base scene operation while a pre-delay is active.
void CInstancedSceneEntity::StartPlayback() {
    if (GetPreDelay() == 0.0f) {
        CSceneEntity::StartPlayback();
    }
}

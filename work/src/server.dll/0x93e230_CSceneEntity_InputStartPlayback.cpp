// src: RTTI (.?AVCSceneEntity@@ in server.dll);
//      Source SDK 2013 game/server/sceneentity.cpp CSceneEntity::InputStartPlayback;
//      reuses work/include/source2/server_entities.h read-only;
//      callees (server.dll:0x9435f0 ClearActivatorTargets, vtable slot 218 StartPlayback).
// Reconstructed Source 2 server CSceneEntity::InputStartPlayback (server.dll:0x93e230, 144 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"
#include "../../include/source2/entity_handle_parts.h"

// src: guess - server.dll:0x9435f0, clears cached target handles whose target name is "!activator"
void CSceneEntity_ClearActivatorTargets(CSceneEntity* pSelf);

// server.dll:0x93e230 (144 B)
void CSceneEntity_InputStartPlayback(CSceneEntity* pSelf, inputdata_t& inputdata) {
    if (pSelf->m_bIsPlayingBack || pSelf->m_bWaitingForActor || pSelf->m_bWaitingForInterrupt) {
        return;
    }

    CSceneEntity_ClearActivatorTargets(pSelf);

    SetHandlePartsFromEntity(pSelf->m_hActivator, inputdata.pActivator);
    pSelf->StartPlayback();
}

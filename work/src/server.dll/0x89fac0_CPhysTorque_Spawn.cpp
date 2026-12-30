// src: RTTI (.?AVCPhysTorque@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_force.h);
//      public Source SDK 2013 game/server/physconstraint.cpp CPhysTorque::Spawn / UTIL_SnapDirectionToAxis;
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      server.dll:0x89fac0 (454 B).

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/server_phys_force.h"
#include "source2/server_engine_entity_ops.h"

extern float VectorNormalize(Vector& v); // src: server.dll:0xb8f280

static inline void SnapDirectionToAxis(Vector& direction, float epsilon) {
    float proj = 1.0f - epsilon;
    for (int i = 0; i < 3; i++) {
        if (fabsf(direction[i]) > proj) {
            if (direction[i] < 0.0f) {
                direction[i] = -1.0f;
            } else {
                direction[i] = 1.0f;
            }
            direction[(i + 1) % 3] = 0.0f;
            direction[(i + 2) % 3] = 0.0f;
            break;
        }
    }
}

// server.dll:0x89fac0 (454 B)
void CPhysTorque_Spawn(CPhysTorque* pSelf, CEntityKeyValues* pKV) {
    CGameSceneNode* pSceneNode = pSelf->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pSceneNode);
    pSelf->m_axis -= pSceneNode->m_vecAbsOrigin;
    VectorNormalize(pSelf->m_axis);
    SnapDirectionToAxis(pSelf->m_axis, 0.002f);

    if (Server_EntityKVHasKey(pKV, 0xb20e433du)) {
        const char* pszName = pSelf->m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_EntityKVRemoveKey(pKV, 0xb20e433du);
    }
    if (Server_EntityKVHasKey(pKV, 0x158de25fu)) {
        const char* pszName = pSelf->m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_EntityKVRemoveKey(pKV, 0x158de25fu);
    }
    Server_BaseEntitySpawnKV(pSelf, pKV);

    if (pSelf->m_spawnflags & SF_THRUST_LOCAL_ORIENTATION) {
        pSelf->m_integrator.m_controlType = 1;
    } else {
        pSelf->m_integrator.m_controlType = 3;
    }
}

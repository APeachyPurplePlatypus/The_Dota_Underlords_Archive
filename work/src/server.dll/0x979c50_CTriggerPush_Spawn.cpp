// src: RTTI .?AVCTriggerPush@@ slot 7; Source SDK game/server/triggers.cpp CTriggerPush::Spawn.
#include "include/w142_trigger_push.h"
#include "source2/server_engine_entity_ops.h"
#include "source2/mathlib_vecmat.h"

// src: public Source SDK CBaseEntity::EntityToWorldTransform; the matrix lives in the scene node
inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

// server.dll:0x979c50 (251 B)
void CTriggerPush::Spawn(CEntityKeyValues* pKeyValues) {
    // Convert pushdir from angles to a vector
    Vector vecAbsDir;
    QAngle angPushDir = { m_vecPushDir.x, m_vecPushDir.y, m_vecPushDir.z };
    AngleVectors(angPushDir, &vecAbsDir, nullptr, nullptr);

    // Transform the vector into entity space
    if (m_bPushDirIsLocal)
        m_vecPushDir = vecAbsDir;
    else
        VectorIRotate(&vecAbsDir, EntityToWorldTransform(this), &m_vecPushDir);

    CollisionProp_UpdateCollision(&m_Collision);
    Server_BaseTriggerInitTrigger(this, pKeyValues);
    Server_BaseTriggerPostInit(this, pKeyValues);

    if (m_flSpeed == 0)
        m_flSpeed = 100;
}

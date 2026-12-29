// src: RTTI .?AVCScriptTriggerPush@@ slot 7; Source SDK game/server/triggers.cpp CTriggerPush::Spawn + CScriptTriggerPush::Spawn.
#include "source2/server_trigger_push.h"
#include "source2/server_engine_entity_ops.h"
#include "source2/mathlib_vecmat.h"

static inline Vector NegateExtent(const Vector& v) {
    Vector r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    return r;
}

// src: public Source SDK CBaseEntity::EntityToWorldTransform; the matrix lives in the scene node
static inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

// server.dll:0x979c50 (251 B, inlined into CScriptTriggerPush::Spawn)
void CTriggerPush::Spawn(CEntityKeyValues* pKeyValues) {
    Vector vecAbsDir;
    QAngle angPushDir = { m_vecPushDir.x, m_vecPushDir.y, m_vecPushDir.z };
    AngleVectors(angPushDir, &vecAbsDir, nullptr, nullptr);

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

// server.dll:0x979ae0 (350 B, slot 7)
void CScriptTriggerPush::Spawn(CEntityKeyValues* pKeyValues) {
    Server_CollisionSetSolidBounds(&m_Collision, pKeyValues, 2, NegateExtent(m_vExtent), m_vExtent);
    CTriggerPush::Spawn(pKeyValues);
}

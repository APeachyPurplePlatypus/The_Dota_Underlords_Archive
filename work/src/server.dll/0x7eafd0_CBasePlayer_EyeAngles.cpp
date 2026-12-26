// src: RTTI .?AVCBasePlayer@@ slot 173; public Source SDK game/server/player.cpp CBasePlayer::EyeAngles.
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/mathlib_vecmat.h"

void AngleMatrix(const QAngle& angles, matrix3x4_t& matrix);                             // src: server.dll:0xb88850
void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // src: server.dll:0xb8ad30
void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles);                            // src: server.dll:0xb8c030
void Server_SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                            // src: server.dll:0x0b49a0

// src: public Source SDK CBaseEntity::EntityToWorldTransform; the transform lives in the scene node
inline const matrix3x4_t& EntityToWorldTransform(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return reinterpret_cast<const matrix3x4_t&>(pNode->m_mNodeToWorld);
}

// src: public Source SDK CBaseEntity::GetMoveParent; the parent of the scene node
inline CBaseEntity* GetMoveParent(CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

// server.dll:0x7eafd0 (385 B)
const QAngle& CBasePlayer::EyeAngles() {
    // NOTE: Viewangles are measured *relative* to the parent's coordinate system
    CBaseEntity* pMoveParent = GetMoveParent(this);
    if (!pMoveParent || pMoveParent->EntSlot149()) {
        if (CBaseEntity* pViewEntity = EntitySystemInstance(EntitySystemHandle(m_hViewEntity)))
            return pViewEntity->EyeAngles();
        return LocalEyeAngles();
    }

    // FIXME: Cache off the angles?
    matrix3x4_t eyesToParent, eyesToWorld;
    AngleMatrix(m_pl.v_angle, eyesToParent);
    ConcatTransforms(EntityToWorldTransform(pMoveParent), eyesToParent, eyesToWorld);

    static QAngle angEyeWorld;
    MatrixAngles(eyesToWorld, angEyeWorld);
    return angEyeWorld;
}

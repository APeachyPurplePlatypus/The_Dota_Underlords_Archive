// src: public Source SDK game/client/c_baseentity.cpp C_BaseEntity::GetRenderBounds
#include "../../include/source2/client_entity_model.h"

extern Vector vec3_origin;    // src: client.dll:0x111d0b0
extern QAngle vec3_angle; // src: client.dll:0x111d0c0
bool operator==(const QAngle& a, const QAngle& b); // src: client.dll:0x08f040
void IRotateAABB(const matrix3x4_t& transform, const Vector& vecMinsIn, const Vector& vecMaxsIn, Vector& vecMinsOut, Vector& vecMaxsOut); // src: client.dll:0xad8e30

extern const Vector vec3_invalid; // src: client.dll:0x104a860

// The transform of the node, computed when it is stale (as in RenderableToWorldTransform, client.dll:0x7c61e0).
static inline const matrix3x4_t& GetNodeToWorld(CGameSceneNode* pNode) {
    if (pNode->m_nWorldSpaceDirtyFlags != 0 || *reinterpret_cast<const Vector*>(pNode->m_vRenderOrigin) != vec3_invalid)
        pNode->UpdateWorldTransform();
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

inline CGameSceneNode* CCollisionProperty::GetSceneNode() const {
    return static_cast<C_BaseEntity*>(m_pOuter)->m_pGameSceneNode;
}

inline const QAngle& CCollisionProperty::GetCollisionAngles() const {
    return IsBoundsDefinedInEntitySpace() ? GetSceneNode()->GetAbsAngles() : vec3_angle;
}

// client.dll:0x7c6220 (630 B), slot 195
void C_BaseEntity::GetRenderBounds(Vector& mins, Vector& maxs) {
    if (g_pModelInfo->GetModelType(GetEntityModel(this)) == mod_studio) {
        g_pModelInfo->GetModelBounds(GetEntityModel(this), mins, maxs);
    } else if (GetCollisionProp() && m_pGameSceneNode->GetAbsAngles() == GetCollisionProp()->GetCollisionAngles()) {
        // By default, we'll just snack on the collision bounds, transform them into entity-space, and call it a day.
        mins = GetCollisionProp()->OBBMins();
        maxs = GetCollisionProp()->OBBMaxs();
    } else if (GetCollisionProp() && GetCollisionProp()->m_flRadius != 0.0f) {
        IRotateAABB(GetNodeToWorld(m_pGameSceneNode), GetCollisionProp()->OBBMins(), GetCollisionProp()->OBBMaxs(), mins, maxs);
    } else {
        maxs = vec3_origin;
        mins = maxs;
    }
}

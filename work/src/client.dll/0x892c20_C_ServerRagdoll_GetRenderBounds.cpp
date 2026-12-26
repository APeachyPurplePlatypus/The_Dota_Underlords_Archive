// src: RTTI .?AVC_ServerRagdoll@@ (client.dll vtable 0xe95668, slot 195); public Source SDK game/client/c_serverragdoll.cpp
#include "../../include/source2/client_server_ragdoll.h"

struct matrix3x4_t;
void IRotateAABB(const matrix3x4_t& transform, const Vector& vecMinsIn, const Vector& vecMaxsIn, Vector& vecMinsOut, Vector& vecMaxsOut); // src: client.dll:0xad8e30

extern Vector vec3_origin; // src: client.dll:0x104a860

// The local-to-world matrix of a scene node, brought up to date first (as in C_BaseEntity::RenderableToWorldTransform).
static inline const matrix3x4_t& EntityToWorldTransform(CGameSceneNode* pNode) {
    if (pNode->m_nWorldSpaceDirtyFlags != 0 || *reinterpret_cast<const Vector*>(pNode->m_vRenderOrigin) != vec3_origin)
        pNode->UpdateWorldTransform();
    return *reinterpret_cast<const matrix3x4_t*>(pNode->m_mNodeToWorld);
}

// client.dll:0x892c20 (211 B)
void C_ServerRagdoll::GetRenderBounds(Vector& mins, Vector& maxs) {
    if (!CollisionProp()->IsBoundsDefinedInEntitySpace()) {
        IRotateAABB(EntityToWorldTransform(m_pGameSceneNode), CollisionProp()->OBBMins(), CollisionProp()->OBBMaxs(), mins, maxs);
    } else {
        mins = CollisionProp()->OBBMins();
        maxs = CollisionProp()->OBBMaxs();
    }
}

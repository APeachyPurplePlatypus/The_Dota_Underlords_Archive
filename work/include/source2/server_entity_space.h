#pragma once
// src: public Source SDK game/shared/baseentity_shared.h CBaseEntity::WorldToEntitySpace and EntityToWorldSpace. Free functions here,
//      because the class of server_entities.h does not declare them.
//      CCollisionProperty::CollisionToWorldSpace from the public Source SDK collisionproperty.h; the scale is Source 2.
// Shipped expansions: server.dll:0x4366e0 (world to entity), 0x436800 (entity to world), 0x0aaaf0 (world to entity),
//      0x814870 and 0x0a25a0 (collision to world).
#include "collision_property_inlines.h"
#include "mathlib/vector_compare.h"

void VectorITransform(const Vector& in1, const matrix3x4_t& in2, Vector& out);                                   // src: server.dll:0xb8f1e0
void VectorTransform(const Vector* __restrict in1, const matrix3x4_t& __restrict in2, Vector* __restrict out); // src: server.dll:0xb8f470

// public Source SDK mathlib.h, the overload with references
inline void VectorTransform(const Vector& in1, const matrix3x4_t& in2, Vector& out) { VectorTransform(&in1, in2, &out); }

inline void WorldToEntitySpace(const CBaseEntity* pEntity, const Vector& in, Vector* pOut)
{
    if (pEntity->m_pGameSceneNode->GetAbsAngles() == vec3_angle)
        VectorSubtract(in, pEntity->m_pGameSceneNode->GetAbsOrigin(), *pOut);
    else
        VectorITransform(in, EntityToWorldTransform(pEntity->m_pGameSceneNode), *pOut);
}

inline void EntityToWorldSpace(const CBaseEntity* pEntity, const Vector& in, Vector* pOut)
{
    if (pEntity->m_pGameSceneNode->GetAbsAngles() == vec3_angle)
        VectorAdd(in, pEntity->m_pGameSceneNode->GetAbsOrigin(), *pOut);
    else
        VectorTransform(&in, EntityToWorldTransform(pEntity->m_pGameSceneNode), pOut);
}

inline const Vector& CCollisionProperty::CollisionToWorldSpace(const Vector& in, Vector* pResult) const
{
    if (!IsBoundsDefinedInEntitySpace() || GetCollisionAngles() == vec3_angle)
        VectorMA(GetCollisionOrigin(), GetSceneNode()->GetAbsScale(), in, *pResult);
    else
        VectorTransform(in, CollisionToWorldTransform(), *pResult);
    return *pResult;
}

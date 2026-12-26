// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::WorldSpaceAABB
#include "source2/collision_property_inlines.h"

void TransformAABB(const matrix3x4_t& transform, const Vector& vecMinsIn, const Vector& vecMaxsIn, Vector& vecMinsOut, Vector& vecMaxsOut); // client.dll:0xadc9b0

// client.dll:0x735e70 (364 B)
void CCollisionProperty::WorldSpaceAABB(Vector* pWorldMins, Vector* pWorldMaxs) const {
    const Vector& vecMins = m_vecMins;
    const Vector& vecMaxs = m_vecMaxs;
    if (!IsBoundsDefinedInEntitySpace() || GetCollisionAngles() == vec3_angle) {
        VectorMA(GetCollisionOrigin(), GetSceneNode()->GetAbsScale(), vecMins, *pWorldMins);
        VectorMA(GetCollisionOrigin(), GetSceneNode()->GetAbsScale(), vecMaxs, *pWorldMaxs);
    } else {
        TransformAABB(CollisionToWorldTransform(), vecMins, vecMaxs, *pWorldMins, *pWorldMaxs);
    }
}

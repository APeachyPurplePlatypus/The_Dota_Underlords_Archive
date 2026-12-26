// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::NormalizedToWorldSpace; the client copy is client.dll:0x833b90
#define GAME_DLL
#include "source2/collision_property_inlines.h"

void VectorTransform(const Vector* __restrict in1, const matrix3x4_t& __restrict in2, Vector* __restrict out); // src: server.dll:0xb8f470
// public SDK mathlib.h reference overload
inline void VectorTransform(const Vector& in1, const matrix3x4_t& in2, Vector& out) { VectorTransform(&in1, in2, &out); }

inline const Vector& CCollisionProperty::CollisionToWorldSpace(const Vector& in, Vector* pResult) const {
    if (!IsBoundsDefinedInEntitySpace() || GetCollisionAngles() == vec3_angle) {
        VectorMA(GetCollisionOrigin(), GetSceneNode()->GetAbsScale(), in, *pResult);
    } else {
        VectorTransform(in, CollisionToWorldTransform(), *pResult);
    }
    return *pResult;
}

// server.dll:0x805950 (326 B)
const Vector& CCollisionProperty::NormalizedToWorldSpace(const Vector& in, Vector* pResult) const {
    Vector vecCollisionSpace;
    NormalizedToCollisionSpace(in, &vecCollisionSpace);
    CollisionToWorldSpace(vecCollisionSpace, pResult);
    return *pResult;
}

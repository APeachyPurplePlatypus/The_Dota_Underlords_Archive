// src: public Source SDK game/shared/collisionproperty.h CCollisionProperty::WorldToCollisionSpace, with the scale of the scene node.
#define GAME_DLL
#include "source2/collision_property_inlines.h"

void VectorITransform(const Vector& in1, const matrix3x4_t& in2, Vector& out); // src: server.dll:0xb8f1e0

// server.dll:0x44f890 (372 B)
const Vector& CCollisionProperty::WorldToCollisionSpace(const Vector& in, Vector* pResult) const {
    float flScale = GetSceneNode()->GetAbsScale();
    if (flScale == 0.0f) {
        *pResult = vec3_origin;
        return *pResult;
    }

    if (!IsBoundsDefinedInEntitySpace() || GetCollisionAngles() == vec3_angle) {
        VectorSubtract(in, GetCollisionOrigin(), *pResult);
        *pResult /= flScale;
    } else {
        const matrix3x4_t& mCollisionToWorld = CollisionToWorldTransform();
        VectorITransform(in, mCollisionToWorld, *pResult);
        *pResult /= flScale * flScale;
    }
    return *pResult;
}

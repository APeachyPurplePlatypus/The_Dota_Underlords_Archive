// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::CollisionToWorldTransform
#define GAME_DLL
#include "source2/collision_property_inlines.h"
#include "source2/mathlib_types.h"

void SetScaleMatrix(float x, float y, float z, matrix3x4_t& dst); // src: server.dll:0xb8eb40 (public Source SDK mathlib.h)

// public Source SDK mathlib.h
inline void SetScaleMatrix(float flScale, matrix3x4_t& dst) { SetScaleMatrix(flScale, flScale, flScale, dst); }
inline void PositionMatrix(const Vector& position, matrix3x4_t& mat) {
    mat[0][3] = position.x;
    mat[1][3] = position.y;
    mat[2][3] = position.z;
}

// server.dll:0xa2490 (269 B)
const matrix3x4_t& CCollisionProperty::CollisionToWorldTransform() const {
    if (IsBoundsDefinedInEntitySpace())
        return EntityToWorldTransform(GetSceneNode());

    static matrix3x4_t s_matTemp[4];
    static int s_nIndex = 0;

    matrix3x4_t& matResult = s_matTemp[s_nIndex];
    s_nIndex = (s_nIndex + 1) & 0x3;

    SetScaleMatrix(GetSceneNode()->GetAbsScale(), matResult);
    PositionMatrix(GetCollisionOrigin(), matResult);
    return matResult;
}

// src: RTTI .?AUCCollisionProperty@@; public Source SDK game/shared/collisionproperty.cpp / .h
#include "../../include/source2/client_entities.h"

// public SDK collisionproperty.h; client.dll:0x833b9f
bool operator==(const QAngle& a, const QAngle& b); // src: client.dll:0x08f040
extern QAngle vec3_angle;                          // src: client.dll:0x111d0c0
struct matrix3x4_t;
void VectorTransform(const Vector* __restrict in1, const matrix3x4_t& __restrict in2, Vector* __restrict out); // src: client.dll:0xadd570
// public SDK mathlib.h reference overload
inline void VectorTransform(const Vector& in1, const matrix3x4_t& in2, Vector& out) { VectorTransform(&in1, in2, &out); }

inline CGameSceneNode* CCollisionProperty::GetSceneNode() const {
    return static_cast<C_BaseEntity*>(m_pOuter)->m_pGameSceneNode;
}

inline const QAngle& CCollisionProperty::GetCollisionAngles() const {
    return GetSceneNode()->GetAbsAngles();
}

inline void CCollisionProperty::NormalizedToCollisionSpace(const Vector& in, Vector* pResult) const {
    pResult->x = m_vecMins.x + (m_vecMaxs.x - m_vecMins.x) * in.x;
    pResult->y = m_vecMins.y + (m_vecMaxs.y - m_vecMins.y) * in.y;
    pResult->z = m_vecMins.z + (m_vecMaxs.z - m_vecMins.z) * in.z;
}

inline const Vector& CCollisionProperty::CollisionToWorldSpace(const Vector& in, Vector* pResult) const {
    // Makes sure we don't re-use the same temp twice
    if (!IsBoundsDefinedInEntitySpace() || GetCollisionAngles() == vec3_angle) {
        float flScale = GetSceneNode()->GetAbsScale();
        const Vector& vecOrigin = GetSceneNode()->GetAbsOrigin();
        pResult->x = in.x * flScale + vecOrigin.x;
        pResult->y = in.y * flScale + vecOrigin.y;
        pResult->z = in.z * flScale + vecOrigin.z;
    } else {
        VectorTransform(in, CollisionToWorldTransform(), *pResult);
    }
    return *pResult;
}

// client.dll:0x833b90 (326 B)
const Vector& CCollisionProperty::NormalizedToWorldSpace(const Vector& in, Vector* pResult) const {
    Vector vecCollisionSpace;
    NormalizedToCollisionSpace(in, &vecCollisionSpace);
    CollisionToWorldSpace(vecCollisionSpace, pResult);
    return *pResult;
}

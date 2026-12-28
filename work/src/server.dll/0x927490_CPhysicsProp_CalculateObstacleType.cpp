// src: server.dll:0x927490, called by CPhysicsProp::UpdateOnRemove (0x924750) and 0x924830; public Source SDK
//      game/shared/collisionproperty.h (OBBSize).
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_physics_object.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/mathlib/vector_inlines.h"

enum { OBSTACLE_NONE = 0, OBSTACLE_CELLS = 1 }; // the values of CNavObstructionManager::ObstacleType_t

inline Vector OBBSize(const CCollisionProperty& collision) {
    Vector temp;
    temp.x = collision.OBBMaxs().x - collision.OBBMins().x;
    temp.y = collision.OBBMaxs().y - collision.OBBMins().y;
    temp.z = collision.OBBMaxs().z - collision.OBBMins().z;
    return temp;
}

inline float PhysicsMass(const CPhysicsProp* pProp) { return VPhysicsGetObject(pProp)->GetMass(); }

// server.dll:0x927490 (339 B)
int CPhysicsProp::CalculateObstacleType() {
    const float HEAVIEST_PUSHED_ASIDE = 100.0f;
    const float SMALLEST_OBSTACLE = 18.0f;

    CCollisionProperty* pCollision = GetCollisionProp();
    if (!pCollision)
        return OBSTACLE_NONE;

    uint8_t nFunctionMask = static_cast<uint8_t>(pCollision->m_collisionAttribute.m_nCollisionFunctionMask.m_Value);
    if ((nFunctionMask & 0x3u) == 0 || pCollision->m_nSolidType == 0 || (nFunctionMask & COLLISION_FUNCTION_SOLID_CONTACT) == 0)
        return OBSTACLE_NONE;

    if (!VPhysicsGetObject(this) || PhysicsMass(this) <= HEAVIEST_PUSHED_ASIDE)
        return OBSTACLE_NONE;

    if (OBBSize(m_Collision).LengthSqr() <= SMALLEST_OBSTACLE * SMALLEST_OBSTACLE)
        return OBSTACLE_NONE;
    return OBSTACLE_CELLS;
}

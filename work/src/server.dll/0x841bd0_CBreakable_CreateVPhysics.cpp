// src: RTTI CBreakable, server.dll slot 53 (+0x1a8).
// src: guess - CreateVPhysics follows CFuncBrush and reports whether physics creation succeeded.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_breakable.h"

bool CBreakable::CreateVPhysics() {
    const int collisionGroup = !GetCollisionProp() ? 4 : GetCollisionProp()->m_CollisionGroup;
    return CollisionProp_SetSolidParams(&m_Collision, 3, collisionGroup, 0) != nullptr;
}

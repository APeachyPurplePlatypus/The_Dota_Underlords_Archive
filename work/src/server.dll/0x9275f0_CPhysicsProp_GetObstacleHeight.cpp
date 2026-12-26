#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_nav_physics_interface.h"
#include "source2/nav_extent.h"

// src: guess - INavObstacle slot 9 returns the world-space height (server.dll:0x9275f0).
float CPhysicsProp::GetObstacleHeight() {
    Extent bounds;
    Server_NavPhysWorldSpaceBounds(&m_Collision, &bounds.lo, &bounds.hi);
    return bounds.hi.z - bounds.lo.z;
}

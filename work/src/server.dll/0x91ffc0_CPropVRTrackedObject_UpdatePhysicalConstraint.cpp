// Called when the tracked object spawns (server.dll:0x9200f0) and after its first safe location is found (0x920da0).
#define GAME_DLL
#include "source2/server_prop_vr_tracked_object.h"
#include "source2/server_collision_attribute_change.h"

// server.dll:0x91ffc0 (299 B)
void CPropVRTrackedObject::UpdatePhysicalConstraint() {
    if (m_bShouldBePhysicallyConstrained && m_bFoundInitialSafeLocation && m_hNoCollisionReasons.Count() == 0)
        CollisionProp_AddFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    else
        CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
}

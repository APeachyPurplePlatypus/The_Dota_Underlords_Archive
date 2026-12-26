// src: RTTI .?AVCPhysHinge@@ slot 211; public Source SDK game/server/physconstraint.cpp CPhysHinge::OnConstraintSetup.
#include "source2/server_phys_hinge.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_physics_object.h"

enum { DATAOBJECT_VPHYSICS_WATCHERS = 6 }; // guess: name; the data object 0x8b74a0 creates
void WatchVPhysicsStateChanges(CBaseEntity* pWatcher, CBaseEntity* pPhysicsEntity, int nDataObject); // src: server.dll:0x8b74a0; public Source SDK
void Server_PhysConstraintOnConstraintSetup(CPhysConstraint* pSelf, hl_constraint_info_t& info);     // src: server.dll:0x8a4760

// server.dll:0x8a61b0 (275 B)
void CPhysHinge::OnConstraintSetup(hl_constraint_info_t& info) {
    CBaseEntity* pEntity0 = EntityInstanceFromHandle(g_pEntityList, CBaseHandle(info.pObjects[0]->GetEntityHandle()));
    if (pEntity0 && info.pObjects[0]->GetMotionType() != 0)
        WatchVPhysicsStateChanges(this, pEntity0, DATAOBJECT_VPHYSICS_WATCHERS);

    CBaseEntity* pEntity1 = EntityInstanceFromHandle(g_pEntityList, CBaseHandle(info.pObjects[1]->GetEntityHandle()));
    if (pEntity1 && info.pObjects[1]->GetMotionType() != 0)
        WatchVPhysicsStateChanges(this, pEntity1, DATAOBJECT_VPHYSICS_WATCHERS);

    Server_PhysConstraintOnConstraintSetup(this, info);
}

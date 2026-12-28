// Link group: 0x803d60 does not read the motion type, and only the link takes the argument away from its callers.
#define GAME_DLL
#include "source2/server_collision_vphysics_init.h"

// server.dll:0x803d60 (930 B), a neighbour that does not match yet. The motion type is not read.
IPhysAggregateInstance* CollisionProp_VPhysicsInitBBox(
    CCollisionProperty* pProp, int, int nCollisionGroup, const Vector& vecMins, const Vector& vecMaxs) {
    GetOuter(pProp)->VPhysicsDestroyObject();
    static_cast<CBaseModelEntity*>(GetOuter(pProp))->m_Collision.SetCollisionBounds(vecMins, vecMaxs);
    SetCollisionGroup(pProp, nCollisionGroup);
    AddSolidMaskOfEntity(pProp);
    CollisionProp_CollisionGroupChanged(pProp);
    SetSolid(pProp, SOLID_BBOX);
    EntitySetMoveType(GetOuter(pProp), MOVETYPE_PUSH, MOVECOLLIDE_DEFAULT);
    CBodyComponentServer* pBodyComponent = GetBodyComponent(GetOuter(pProp)->m_pEntity);
    SetIdealMotionType(pBodyComponent, MOTION_TYPE_KEYFRAMED);
    return BodyComponent_SetupPhysics(pBodyComponent, GetOuter(pProp));
}

#include "../server.dll/0x872d60_CItem_CreateItemVPhysicsObject.cpp"
#include "../server.dll/0x8720b0_CItemGenericTriggerHelper_InitTrigger.cpp"

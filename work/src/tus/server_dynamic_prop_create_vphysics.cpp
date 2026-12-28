// Link group: 0x804110 does not read its second parameter, and only the link takes the argument away from its caller.
// The second source has two more callers, so that the link does not write the group of one caller into the body.
// src: vtable slot 53 of CDynamicProp; public Source SDK props.cpp CDynamicProp::CreateVPhysics
#define GAME_DLL
#include "source2/server_collision_vphysics_init.h"

// server.dll:0x804110 (942 B); the declared name of the callers is an older guess. The second parameter is not read.
void Server_CollisionSetSolidBounds(
    CCollisionProperty* pProp, CEntityKeyValues*, int32_t nCollisionGroup, const Vector& vecMins, const Vector& vecMaxs) {
    GetOuter(pProp)->VPhysicsDestroyObject();
    pProp->SetCollisionBounds(vecMins, vecMaxs);
    SetCollisionGroup(pProp, nCollisionGroup);
    AddSolidMaskOfEntity(pProp);
    CollisionProp_CollisionGroupChanged(pProp);
    SetSolid(pProp, SOLID_OBB);
    EntitySetMoveType(GetOuter(pProp), MOVETYPE_PUSH, MOVECOLLIDE_DEFAULT);
    CBodyComponentServer* pBodyComponent = GetBodyComponent(GetOuter(pProp)->m_pEntity);
    if (pBodyComponent)
        SetIdealMotionType(pBodyComponent, MOTION_TYPE_KEYFRAMED);
    BodyComponent_SetupPhysics(pBodyComponent, GetOuter(pProp));
}

#include "../server.dll/0x3d4190_Server_EngineEntityOps.cpp"
#include "source2/server_devtest.h"

enum { COLLISION_GROUP_INTERACTIVE = 4 }; // guess: public SDK collision groups

// server.dll:0x71a070 (306 B)
bool CDynamicProp::CreateVPhysics() {
    if (m_bCreateNonSolid) {
        Server_CollisionSetSolidBounds(&m_Collision, nullptr, COLLISION_GROUP_INTERACTIVE, m_Collision.m_vecMins, m_Collision.m_vecMaxs);
        CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    } else {
        int nCollisionGroup = !GetCollisionProp() ? COLLISION_GROUP_INTERACTIVE : GetCollisionProp()->m_CollisionGroup;
        CollisionProp_SetSolidParams(&m_Collision, MOTION_TYPE_KEYFRAMED, nCollisionGroup, false);
    }
    return true;
}

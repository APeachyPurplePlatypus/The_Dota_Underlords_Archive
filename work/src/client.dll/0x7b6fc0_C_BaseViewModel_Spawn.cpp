// src: RTTI .?AVC_BaseViewModel@@ (slot 7, twin of server.dll:0x7f0e60 CBaseViewModel::Spawn);
//      public Source SDK baseviewmodel_shared.cpp CBaseViewModel::Spawn
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_collision_bounds.h"

void CollisionProp_SetSolidNone(CCollisionProperty* pProp);                    // src: client.dll:0x833430
void Entity_SetAnimTime(C_BaseEntity* pEntity, float flAnimTime, int nFlags); // src: client.dll:0x262040 guess: name

static const uint32_t EF_NOSHADOW = 0x10; // src: public SDK const.h

// client.dll:0x7b6fc0 (349 B, slot 7)
void C_BaseViewModel::SpawnFromKeyValues(CEntityKeyValues* pKV)
{
    C_BaseAnimating::SpawnFromKeyValues(pKV);
    m_Collision.SetCollisionBounds(Vector(-8.0f, -4.0f, -2.0f), Vector(8.0f, 4.0f, 2.0f));
    CollisionProp_SetSolidNone(&m_Collision);
    AddEffects(EF_NOSHADOW);
    Entity_SetAnimTime(this, ReadClientCurTime(), 0);
}

// src: RTTI .?AVC_BreakableProp@@ (vtable client.dll:0xe1e888, slot 267 -> 0x606b70, 186 B; shared by C_DynamicProp,
//      C_PhysicsProp ...); schema C_BreakableProp m_hPhysicsAttacker +0x9c8, m_flLastPhysicsInfluenceTime +0x9cc;
//      body = Source SDK CBreakableProp::HasPhysicsAttacker (props.cpp); server twin server.dll:0x70f480.
#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_props.h"

// client.dll:0x606b70 (186 B)
C_BasePlayer* C_BreakableProp::HasPhysicsAttacker(float dt)
{
    if (ReadClientCurTime() - dt <= m_flLastPhysicsInfluenceTime)
        return static_cast<C_BasePlayer*>(EntityFromHandle(m_hPhysicsAttacker));
    return nullptr;
}

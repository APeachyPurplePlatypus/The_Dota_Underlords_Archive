// src: RTTI .?AVCBreakableProp@@ (vtable server.dll:0xedf4a0, slot 198 +0x630 -> 0x70f480, 186 B; shared by
//      CDynamicProp, CPhysicsProp ...); schema CBreakableProp m_hPhysicsAttacker +0x8e0, m_flLastPhysicsInfluenceTime +0x8e4;
//      body = Source SDK CBreakableProp::HasPhysicsAttacker (props.cpp).
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w174_dac_entity_lookup.h"

// server.dll:0x70f480 (186 B)
CBasePlayer* CBreakableProp::HasPhysicsAttacker(float dt)
{
    float flCurTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    if (flCurTime - dt <= m_flLastPhysicsInfluenceTime)
        return static_cast<CBasePlayer*>(EntityFromHandle(m_hPhysicsAttacker));
    return nullptr;
}

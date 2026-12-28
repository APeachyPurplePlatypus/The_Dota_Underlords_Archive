// src: RTTI .?AVCBreakableProp@@ slot 98; public Source SDK game/server/props.cpp CBreakableProp::Event_Killed.
#define GAME_DLL
#include "source2/server_disable_motion.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_physics_object.h"

// server.dll:0x70df70 (395 B)
void CBreakableProp::Event_Killed(const CTakeDamageInfo& info) {
    // The pieces get the motion type the prop had before its motion is enabled.
    int nMotionType = static_cast<int8_t>(EntityModelState(this)->m_nIdealMotionType);

    IPhysicsObjectBody* pPhysics = VPhysicsGetObject(this);
    if (pPhysics && !pPhysics->IsMoveable()) {
        EntityEnableMotion(this);
        VPhysicsTakeDamage(info);
    }
    Break(EntityInstanceFromHandle(g_pEntityList, info.m_hInflictor), info, nMotionType);
    CBaseEntity::Event_Killed(info);
}

// src: RTTI .?AVCPhysicsProp@@ slot 266; str "player_held", "player_thrown", "player_dropped".
#include "source2/server_physics_prop_conditions.h"

enum { FVPHYSICS_PLAYER_HELD = 0x0004, FVPHYSICS_WAS_THROWN = 0x0100 }; // public Source SDK vphysics_interface.h

// server.dll:0x927fd0 (436 B)
void CPhysicsPropConditionOps::GetBreakConditions(IBreakConditionWriter* pConditions) {
    pConditions->SetBool("player_held", VPhysicsGetObject(this) && (VPhysicsGetObject(this)->GetGameFlags() & FVPHYSICS_PLAYER_HELD));
    pConditions->SetBool("player_thrown", m_bThrownByPlayer || (VPhysicsGetObject(this) && (VPhysicsGetObject(this)->GetGameFlags() & FVPHYSICS_WAS_THROWN)));
    pConditions->SetBool("player_dropped", m_bDroppedByPlayer);
}

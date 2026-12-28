// src: public Source SDK game/server/props.cpp CPhysicsProp::ClearFlagsThink; physics_shared.h PhysClearGameFlags.
#include "source2/server_entity_think.h"
#include "source2/server_entities.h"
#include "source2/server_physics_prop_conditions.h"

const unsigned short FVPHYSICS_WAS_THROWN = 0x0100; // public Source SDK vphysics_interface.h

// Hash of the lower-case text of the public SDK context name "PROP_CLEARFLAGS".
const uint32_t PROP_CLEARFLAGS_HASH = 0x405d5ae6u;

inline void PhysClearGameFlags(IPhysicsObjectBody* pPhys, unsigned short gameFlags) {
    if (!pPhys)
        return;
    unsigned short flags = static_cast<unsigned short>(pPhys->GetGameFlags());
    flags &= ~gameFlags;
    pPhys->SetGameFlags(flags);
}

// server.dll:0x927810 (243 B)
void CPhysicsProp::ClearFlagsThink() {
    if (!VPhysicsGetObject(this))
        return;

    PhysClearGameFlags(VPhysicsGetObject(this), FVPHYSICS_WAS_THROWN);
    Entity_SetThink(this, nullptr, TICK_NEVER_THINK, ThinkContextToken(PROP_CLEARFLAGS_HASH), nullptr);
}

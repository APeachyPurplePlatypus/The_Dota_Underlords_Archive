// src: public Source SDK game/server/physics_prop_ragdoll.cpp CRagdollProp::ClearFlagsThink; physics_shared.h PhysClearGameFlags.
#include "source2/server_entities.h"
#include "source2/server_entity_think.h"
#include "source2/server_physics_object.h"

const unsigned short FVPHYSICS_WAS_THROWN = 0x0100; // public Source SDK vphysics_interface.h

inline void PhysClearGameFlags(IPhysicsObjectBody* pPhys, unsigned short gameFlags) {
    if (!pPhys)
        return;
    unsigned short flags = static_cast<unsigned short>(pPhys->GetGameFlags());
    flags &= ~gameFlags;
    pPhys->SetGameFlags(flags);
}

// server.dll:0x8c1b10 (157 B)
void CRagdollProp::ClearFlagsThink() {
    PhysClearGameFlags(VPhysicsGetObject(this), FVPHYSICS_WAS_THROWN);
    m_bFirstCollisionAfterLaunch[0] = false;
    Entity_SetThink(this, nullptr, 0.0f, ThinkContextToken(), nullptr);
}

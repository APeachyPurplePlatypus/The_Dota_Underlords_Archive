// CPhysicsProp, server.dll:0x926cd0: do all contacts of the prop belong to entities that hold it back? Tested twice a second.
// src: field name m_fNextCheckDisableMotionContactsTime (data description); public Source SDK vphysics_interface.h
//      IPhysicsFrictionSnapshot; caller CPhysicsProp::VPhysicsUpdate (0x926ea0)
#define GAME_DLL
#include "source2/collision_property_inlines.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_handle_lookup.h"

enum { SF_PHYSPROP_UNKNOWN_10000 = 0x10000 }; // guess: the meaning of this spawn flag is not known

// public Source SDK CBaseEntity::HasSpawnFlags
inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) { return (pEntity->m_spawnflags & nFlags) != 0; }

// server.dll:0x926cd0 (459 B); 4 of 7 references proven, the others masked
bool CPhysicsProp::IsRestingOnMotionDisabledProps() {
    if (!(CurTime() >= m_fNextCheckDisableMotionContactsTime))
        return false;
    m_fNextCheckDisableMotionContactsTime = CurTime() + 0.5f;

    IPhysicsBody* pPhysics = VPhysicsGetObject(this);
    IPhysicsFrictionSnapshot* pSnapshot = pPhysics->CreateFrictionSnapshot();
    while (pSnapshot->IsValid()) {
        CBaseHandle hOther(pSnapshot->GetObject(1)->GetEntityHandle());
        CPhysicsProp* pOther = dynamic_cast<CPhysicsProp*>(EntityInstanceFromHandle(g_pEntityList, hOther));
        if (pOther && !HasSpawnFlags(pOther, SF_PHYSPROP_UNKNOWN_10000))
            return false; // the shipped code does not free the snapshot here

        pSnapshot->NextFrictionData();
    }
    pPhysics->DestroyFrictionSnapshot(pSnapshot);
    return true;
}

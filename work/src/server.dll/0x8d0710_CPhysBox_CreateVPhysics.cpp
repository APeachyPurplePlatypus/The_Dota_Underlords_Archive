// src: public Source SDK game/server/physobj.cpp CPhysBox::CreateVPhysics.
#define GAME_DLL
#include "source2/server_disable_motion.h"
#include "source2/server_phys_box.h"

#define FVPHYSICS_DMG_SLICE 0x0001 // public Source SDK vphysics_interface.h

inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) { return (pEntity->m_spawnflags & nFlags) != 0; }

// public Source SDK physics_shared.cpp
inline void PhysSetGameFlags(IPhysicsObjectBody* pPhys, unsigned short gameFlags) {
    unsigned short flags = pPhys->GetGameFlags() | gameFlags;
    pPhys->SetGameFlags(flags);
}

#define COLLISION_GROUP_DEFAULT 4 // guess: name; the group an entity without a collision property gets

inline int GetCollisionGroup(CBaseEntity* pEntity) { // public Source SDK baseentity.h CBaseEntity::GetCollisionGroup
    if (!pEntity->GetCollisionProp())
        return COLLISION_GROUP_DEFAULT;
    return pEntity->GetCollisionProp()->m_CollisionGroup;
}

// server.dll:0x8d0710 (561 B)
bool CPhysBox::CreateVPhysics() {
    IPhysicsObjectAggregate* pAggregate = static_cast<IPhysicsObjectAggregate*>(CollisionProp_SetSolidParams(&m_Collision, 1, GetCollisionGroup(this), true));
    if (pAggregate && m_massScale > 0 && m_massScale != 1.0f)
        pAggregate->SetMass(pAggregate->GetMass() * m_massScale);

    IPhysicsObjectBody* pPhysics = VPhysicsGetObject(this);
    if (!pPhysics)
        return false;

    if (m_damageType == 1)
        PhysSetGameFlags(pPhysics, FVPHYSICS_DMG_SLICE);

    // Wake it up if not asleep
    if (!HasSpawnFlags(this, SF_PHYSBOX_ASLEEP))
        pPhysics->Wake();

    if (HasSpawnFlags(this, SF_PHYSBOX_MOTIONDISABLED) || m_damageToEnableMotion > 0 || m_flForceToEnableMotion > 0)
        EntityDisableMotion(this);

    return true;
}

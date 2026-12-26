// src: public Source SDK game/server/physobj.cpp CPhysBox::VPhysicsCollision.
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_phys_box.h"

inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) { return (pEntity->m_spawnflags & nFlags) != 0; }

// server.dll:0x8d1330 (230 B)
void CPhysBox::VPhysicsCollision(int index, gamevcollisionevent_t* pEvent) {
    BaseClass::VPhysicsCollision(index, pEvent);

    IPhysicsObjectBody* pPhysObj = pEvent->pObjects[!index];

    // If we have a force to enable motion, and we're still disabled, check to see if this should enable us
    if (m_flForceToEnableMotion) {
        CBaseEntity* pOther = EntityInstanceFromHandle(g_pEntityList, CBaseHandle(pPhysObj->GetEntityHandle()));

        // Don't allow the player to bump an object active if we've requested not to
        if ((pOther && pOther->IsPlayer() && HasSpawnFlags(this, SF_PHYSBOX_PREVENT_PLAYER_TOUCH_ENABLE)) == false) {
            // Large enough to enable motion?
            float flForce = pEvent->collisionSpeed * pEvent->pObjects[!index]->GetMass();
            if (flForce >= m_flForceToEnableMotion)
                EnableMotion();
        }
    }
}

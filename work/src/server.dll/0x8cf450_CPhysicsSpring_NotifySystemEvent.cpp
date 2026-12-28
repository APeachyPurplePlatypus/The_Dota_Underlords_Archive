#include "source2/server_physics_spring.h"
#include "source2/server_phys_constraint.h"

// src: guess - server.dll:0x8a28a0 propagates a teleport between the joint bodies.
void TeleportConstrainedEntity(CBaseEntity* pEntity, IPhysConstraintBody* pReference,
    IPhysConstraintBody* pAttached, const Vector& prevOrigin, const QAngle& prevAngles, bool physicsRotate);

// src: RTTI CPhysicsSpring slot 133, server.dll:0x8cf450 (163 B).
void CPhysicsSpring::NotifySystemEvent(CBaseEntity* pEntity, notify_system_event_t eventType,
    const notify_system_event_params_t& params)
{
    if (eventType != NOTIFY_EVENT_TELEPORT || gpGlobals->m_nTickCount == m_teleportTick)
        return;

    m_teleportTick = gpGlobals->m_nTickCount;
    const notify_teleport_params_t* teleport = params.pTeleport;
    TeleportConstrainedEntity(pEntity, m_pSpring->GetReferenceObject(), m_pSpring->GetAttachedObject(),
        teleport->prevOrigin, teleport->prevAngles, teleport->physicsRotate);
}

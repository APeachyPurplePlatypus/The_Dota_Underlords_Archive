// src: RTTI (.?AVCPhysConstraint@@ in server.dll, vtable 0xf4bdd8 slot 133 -> 0x8a4c40);
//      public Source SDK 2013 game/server/physconstraint.cpp CPhysConstraint::NotifySystemEvent;
//      str ("phys_joint_teleport" @ server.dll:0x1288350, dyninit 0x787f0);
//      callees server.dll:0x0b49a0 (CGameSceneNode::UpdateWorldSpace), 0x8a28a0 (TeleportConstrainedEntity),
//              0xb88c70 (AngleQuaternion(RadianEuler)), 0xb8d780 (QuaternionConjugate).
#include "source2/server_phys_constraint.h"
#include "source2/physics_object_body.h"
#include "source2/phys_revolute_joint.h"
#include "source2/notify_teleport_params.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/mathlib_vecmat.h"

extern ConVar phys_joint_teleport; // src: server.dll:0x1288350 ("phys_joint_teleport")

// src: guess - server.dll:0x8a28a0 propagates a teleport between the joint bodies.
bool TeleportConstrainedEntity(CBaseEntity* pEntity, IPhysConstraintBody* pReference,
    IPhysConstraintBody* pAttached, const Vector& prevOrigin, const QAngle& prevAngles, bool physicsRotate);

// src: public Source SDK mathlib/mathlib_base.cpp; server.dll:0xb8d780
void QuaternionConjugate(const Quaternion& p, Quaternion& q);

// src: public Source SDK mathlib/mathlib_base.cpp QuaternionMult; inlined in server.dll:0x8a4c40
static inline void QuaternionMulInline(const Quaternion& p, const Quaternion& q, Quaternion& qt) {
    qt.x = p.x * q.w + p.y * q.z - p.z * q.y + p.w * q.x;
    qt.y = -p.x * q.z + p.y * q.w + p.z * q.x + p.w * q.y;
    qt.z = p.x * q.y - p.y * q.x + p.z * q.w + p.w * q.z;
    qt.w = p.w * q.w - (p.x * q.x + p.y * q.y + p.z * q.z);
}

// server.dll:0x8a4c40 (2033 B, 7 chunks)
void CPhysConstraint::NotifySystemEvent(CBaseEntity* pNotify, notify_system_event_t eventType,
    const notify_system_event_params_t& params)
{
    if (eventType != NOTIFY_EVENT_TELEPORT)
        return;

    if (gpGlobals->m_nTickCount == m_teleportTick)
        return;

    if ((params.pTeleport->prevOrigin - pNotify->m_pGameSceneNode->GetAbsOrigin()).Length() <= m_minTeleportDistance)
        return;

    m_teleportTick = gpGlobals->m_nTickCount;
    const notify_teleport_params_t* pTeleport = params.pTeleport;
    if (TeleportConstrainedEntity(pNotify, m_pConstraint->GetReferenceObject(), m_pConstraint->GetAttachedObject(),
            pTeleport->prevOrigin, pTeleport->prevAngles, pTeleport->physicsRotate))
        return;

    if (!phys_joint_teleport.GetBool())
        return;

    IPhysicsObjectBody* pRefBody = m_pConstraint->GetReferenceObject()->AsPhysicsObjectBody();
    IPhysicsObjectBody* pAttachedBody = m_pConstraint->GetAttachedObject()->AsPhysicsObjectBody();
    CBaseEntity* pRefEntity = EntityInstanceFromHandle(g_pEntityList, CBaseHandle(pRefBody->GetEntityHandle()));
    CBaseEntity* pAttachedEntity = EntityInstanceFromHandle(g_pEntityList, CBaseHandle(pAttachedBody->GetEntityHandle()));
    CBaseEntity* pOtherEntity = (pNotify != pRefEntity) ? pRefEntity : pAttachedEntity;
    if (!pOtherEntity->IsWorld())
        return;

    Quaternion qDeltaRot = quat_identity;
    if (params.pTeleport->physicsRotate) {
        const float flDeg2Rad = 3.14159265358979323846f / 180.0f;
        const QAngle& angPrev = params.pTeleport->prevAngles;
        Quaternion qPrev(RadianEuler(angPrev.z * flDeg2Rad, angPrev.x * flDeg2Rad, angPrev.y * flDeg2Rad));
        const QAngle& angCur = pNotify->m_pGameSceneNode->GetAbsAngles();
        Quaternion qCur(RadianEuler(angCur.z * flDeg2Rad, angCur.x * flDeg2Rad, angCur.y * flDeg2Rad));
        Quaternion qPrevInv;
        QuaternionConjugate(qPrev, qPrevInv);
        QuaternionMulInline(qCur, qPrevInv, qDeltaRot);
    }

    Vector vecPrevOrigin = params.pTeleport->prevOrigin;
    Vector vecCurOrigin = pNotify->m_pGameSceneNode->GetAbsOrigin();
    Vector vecDeltaPos = vecCurOrigin - vecPrevOrigin;

    if (pOtherEntity == EntityInstanceFromHandle(g_pEntityList, CBaseHandle(pRefBody->GetEntityHandle()))) {
        Quaternion qNewWorldRot;
        QuaternionMulInline(qDeltaRot, m_pConstraint->GetAnchorOrientationA(), qNewWorldRot);
        m_pConstraint->SetLocalAnchorOrientationA(pRefBody->WorldToLocalRotation(qNewWorldRot));

        Vector vecNewWorldPos = vecDeltaPos + m_pConstraint->GetAnchorPositionA();
        m_pConstraint->SetLocalAnchorPositionA(pRefBody->WorldToLocalPoint(vecNewWorldPos));
    } else {
        Quaternion qNewWorldRot;
        QuaternionMulInline(qDeltaRot, m_pConstraint->GetAnchorOrientationB(), qNewWorldRot);
        m_pConstraint->SetLocalAnchorOrientationB(pAttachedBody->WorldToLocalRotation(qNewWorldRot));

        Vector vecNewWorldPos = vecDeltaPos + m_pConstraint->GetAnchorPositionB();
        m_pConstraint->SetLocalAnchorPositionB(pAttachedBody->WorldToLocalPoint(vecNewWorldPos));
    }
}

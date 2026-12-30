// src: RTTI .?AVCPhysSlideConstraint@@ vtable slot 9 (Activate);
//      data description server.dll:0x8a92e0 ("SoundThink" -> 0x8a9f00);
//      public Source SDK game/server/physconstraint.cpp CPhysSlideConstraint::Activate.
//      Uses /GL LTCG TU-internal gpGlobals (server.dll:0x125e630) so whole-program escape analysis
//      knows stores through `this` cannot alias gpGlobals.
#include <math.h>

#include "source2/server_phys_slide_constraint.h"
#include "source2/physics_object_body.h"
#include "source2/server_curtime.h"
#include "source2/mathlib/vector_inlines.h"

CGlobalVarsBase* gpGlobals = nullptr; // src: server.dll:0x125e630 (TU-internal under /GL)

// server.dll:0x8aa040 (1010 B, 3 chunks)
void CPhysSlideConstraint::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);

    if (!static_cast<bool>((m_spawnflags >> 4) & 1u)) {
        if (!ActivateConstraint()) {
            Server_RemoveEntity(g_pGameEntitySystem, this);
        }
    }

    m_soundInfo.OnActivate(this);

    Vector vecAxis = m_axisEnd - m_pGameSceneNode->GetAbsOrigin();
    VectorNormalize(vecAxis);
    for (int i = 0; i < 3; i++) {
        if (fabsf(vecAxis[i]) > 0.998f) {
            if (vecAxis[i] < 0.0f) {
                vecAxis[i] = -1.0f;
            } else {
                vecAxis[i] = 1.0f;
            }
            vecAxis[(i + 1) % 3] = 0.0f;
            vecAxis[(i + 2) % 3] = 0.0f;
            break;
        }
    }

    if (!m_pConstraint) {
        return;
    }

    {
        IPhysicsObjectBody* pRef = m_pConstraint->GetReferenceObject()->AsPhysicsObjectBody();
        IPhysicsObjectBody* pAttached = m_pConstraint->GetAttachedObject()->AsPhysicsObjectBody();

        Vector vecAttachedPos;
        pAttached->GetPositionAndAngles(&vecAttachedPos, nullptr);

        Vector vecRefPos;
        pRef->GetPositionAndAngles(&vecRefPos, nullptr);

        Vector vecDiff = vecAttachedPos - vecRefPos;
        m_soundInfo.m_forwardAxis = vecAxis;
        m_soundInfo.m_vSampler.m_prevSample = vecDiff;
        m_soundInfo.m_vSampler.m_fPrevSampleTime = CurTime();

        SetThink(static_cast<BASEPTR>(&CPhysSlideConstraint::SoundThink), 0.0f, CUtlStringToken(0), nullptr);
        SetNextThink(CurTime() + 0.09f, CUtlStringToken(0));
    }

    if (nActivateType == 0 && m_initialOffset != 0.0f) {
        CPhysSlideMotor motor(m_pConstraint);
        IPhysSlideMotor* pMotor = &motor;
        if (pMotor->IsSlideActive()) {
            IPhysicsObjectBody* pBody = m_pConstraint->GetAttachedObject()->AsPhysicsObjectBody();
            if (pBody) {
                PhysJointLimits_t limits;
                pMotor->GetLimits(limits);

                float flOffset = m_initialOffset;
                float flDist;
                if (flOffset > 0.0f) {
                    flDist = ((flOffset < 1.0f) ? flOffset : 1.0f) * limits.m_flMax;
                } else {
                    flDist = -(((flOffset > -1.0f) ? flOffset : -1.0f) * limits.m_flMin);
                }

                pBody->SetPosition(pBody->GetPosition() + pMotor->GetWorldAxis() * flDist);
            }
        }
    }
}

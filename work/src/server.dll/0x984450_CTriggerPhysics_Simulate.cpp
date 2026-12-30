// src: RTTI (.?AVCTriggerPhysics@@ in server.dll, secondary base IMotionEvent at +0x7e0, vtable 0xf864e0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_physics.h);
//      imp (tier0.dll!V_expf); public Source SDK game/server/triggers.cpp CTriggerPhysics::Simulate.
// Reconstructed Source 2 server CTriggerPhysics::Simulate (server.dll:0x984450, 1155 B across 3 chunks).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_trigger_physics.h"
#include "source2/physics_object_body.h"
#include "source2/mathlib_vector_inlines.h"

extern "C" __declspec(dllimport) float V_expf(float x);

static float ComputeDampingFactor(float flDamping, float flDeltaTime) {
    float flDamp = flDamping * flDeltaTime;
    if (flDamp < 0.5f) {
        return 1.0f / (flDamp + 1.0f);
    }
    return V_expf(-flDamp);
}

// server.dll:0x984450 (1155 B)
IMotionEvent::simresult_e CTriggerPhysics::Simulate(
    IPhysicsMotionController* pController,
    IPhysicsObjectBody* pObject,
    float deltaTime,
    Vector& linear,
    Vector& angular) {
    linear.Zero();
    angular.Zero();

    if (!pController || !pObject || m_bDisabled) {
        return SIM_NOTHING;
    }

    if (m_linearDamping >= 0.0f) {
        float flFactor = ComputeDampingFactor(m_linearDamping, deltaTime);
        linear -= (1.0f - flFactor) * pObject->GetLinearVelocity();
    }

    if (m_linearLimit >= 0.0f) {
        Vector vel = pObject->GetLinearVelocity();
        float flSpeed = vel.Length();
        if (flSpeed > m_linearLimit) {
            linear -= vel * (1.0f - (m_linearLimit / flSpeed));
        }
    }

    if (m_angularDamping >= 0.0f) {
        float flFactor = ComputeDampingFactor(m_angularDamping, deltaTime);
        angular -= (1.0f - flFactor) * pObject->GetAngularVelocity();
    }

    if (m_angularLimit >= 0.0f) {
        Vector angVel = pObject->GetAngularVelocity();
        float flAngSpeed = angVel.Length();
        if (flAngSpeed > m_angularLimit) {
            angular -= angVel * (1.0f - (m_angularLimit / flAngSpeed));
        }
    }

    if (m_linearForce != 0.0f) {
        if (m_bCollapseToForcePoint) {
            Vector vecTarget = m_vecLinearForcePointAtWorld;
            float flMass = pObject->GetMass();
            Vector vecPos = pObject->GetMassCenterWorldPosition();
            Vector vecVel = pObject->GetLinearVelocity();

            float flOmega = m_flFrequency * 6.2831855f;
            float flDamp = (m_flDampingRatio * 2.0f) * flMass * flOmega;
            float flStiff = flOmega * flMass * flOmega;
            float flInvMass = 1.0f / flMass;

            float flDampInvM = flDamp * flInvMass;
            float flStiffInvM = flStiff * flInvMass;
            float flHStiffInvM = flStiffInvM * deltaTime;
            float flDenom = 1.0f / (((flDampInvM + flHStiffInvM) * deltaTime) + 1.0f);

            Vector vecNewVel = (vecVel - (vecPos - vecTarget) * flHStiffInvM) * flDenom;
            linear += vecNewVel - vecVel;
        } else {
            linear += m_vecLinearForceDirection * m_linearForce * deltaTime;
        }
    }

    return SIM_GLOBAL_VELOCITY;
}

// The joint that welds the body of a tracked object to its controller gets softer while the body touches something.
// src: RTTI CPropVRTrackedObject slot 273; schema m_vWeldTransformPosition
#define GAME_DLL
#include "source2/server_prop_vr_tracked_object.h"
#include "source2/server_physics_object.h"
#include "source2/physics_hierarchy_joint.h"

constexpr float WELD_FREQUENCY = 45.0f;
constexpr float WELD_DAMPING_RATIO = 1.0f;
constexpr float WELD_BLEND_RATE = 0.1f;
constexpr float WELD_FREQUENCY_IN_CONTACT = 5.0f;
constexpr float WELD_DAMPING_RATIO_IN_CONTACT = 0.7f;
constexpr float WELD_BLEND_RATE_IN_CONTACT = 0.5f;

inline float Blend(float flCurrent, float flTarget, float flRate) { return flCurrent * (1.0f - flRate) + flTarget * flRate; }

// server.dll:0x9218d0 (442 B)
void CPropVRTrackedObject::UpdateWeldSoftness() {
    IPhysicsObjectBody* pBody = VPhysicsGetObject(static_cast<CBaseEntity*>(m_Collision.m_pOuter));
    if (!pBody || !m_pWeldJoint)
        return;

    bool bInContact = pBody->GetFrictionSnapshot(0, 0) != nullptr;
    CPhysicsJointAccess joint(m_pWeldJoint);

    float flFrequency = joint->GetLinearFrequency();
    float flTargetFrequency = bInContact ? WELD_FREQUENCY_IN_CONTACT : WELD_FREQUENCY;
    float flDampingRatio = joint->GetLinearDampingRatio();
    float flTargetDampingRatio = bInContact ? WELD_DAMPING_RATIO_IN_CONTACT : WELD_DAMPING_RATIO;
    float flRate = bInContact ? WELD_BLEND_RATE_IN_CONTACT : WELD_BLEND_RATE;

    flFrequency = Blend(flFrequency, flTargetFrequency, flRate);
    flDampingRatio = Blend(flDampingRatio, flTargetDampingRatio, flRate);
    joint->SetLinearFrequency(flFrequency);
    joint->SetLinearDampingRatio(flDampingRatio);
    joint->SetAngularFrequency(flFrequency);
    joint->SetAngularDampingRatio(flDampingRatio);
}

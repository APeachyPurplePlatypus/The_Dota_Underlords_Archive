// src: RTTI .?AVCPhysicsDelegate@C_RopeKeyframe@@ (client.dll vtable 0xd99358, slot 0);
//      body: Source SDK 2013 game/client/c_rope.cpp C_RopeKeyframe::CPhysicsDelegate::GetNodeForces
// Reconstructed Source 2 client C_RopeKeyframe::CPhysicsDelegate::GetNodeForces (0x8000f0, 726 B).

#include "../../include/source2/client_rope_keyframe.h"
#include "../../include/source2/mathlib/vector_inlines.h"
#include "../../include/source2/tier1/convar.h"

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

enum {
    ROPE_NO_GRAVITY = 0x100, // src: Source SDK 2013 shared/rope_shared.h
};

extern ConVar rope_shake;                             // src: client.dll:0x11682f0 (m_pParent at 0x1168328)
extern Vector vec3_origin;                            // src: client.dll:0x111d0b0
Vector GetWindspeedAtLocation(const Vector& vLoc);    // src: client.dll:0x847e60
void RandomVector(Vector& vOut, float minVal, float maxVal); // src: client.dll:0xadc320

// client.dll:0x8000f0 (726 B)
void C_RopeKeyframe::CPhysicsDelegate::GetNodeForces(CSimplePhysics::CNode* pNodes, int iNode, Vector* pAccel) {
    (void)pNodes;

    // Gravity.
    if (!(m_pKeyframe->m_RopeFlags & ROPE_NO_GRAVITY)) {
        pAccel->Init(0.0f, 0.0f, -1500.0f);
    }

    // Wind.
    if (!m_pKeyframe->m_LinksTouchingSomething.IsBitSet(iNode) && m_pKeyframe->m_bApplyWind) {
        Vector vecWind = GetWindspeedAtLocation(m_pKeyframe->m_pGameSceneNode->GetAbsOrigin());
        if (vecWind.LengthSqr() > 0.0f) {
            *pAccel += vecWind * 10.0f;
        } else if (m_pKeyframe->m_flCurrentGustLifetime != 0.0f &&
                   m_pKeyframe->m_flCurrentGustTimer < m_pKeyframe->m_flCurrentGustLifetime) {
            float flScale = 1.0 - cos((m_pKeyframe->m_flCurrentGustTimer / m_pKeyframe->m_flCurrentGustLifetime) * M_PI);
            *pAccel += m_pKeyframe->m_vWindDir * flScale;
        }
    }

    // Shake.
    if (rope_shake.GetInt()) {
        Vector vecShake;
        RandomVector(vecShake, -15000.0f, 15000.0f);
        *pAccel += vecShake;
    }

    // Impulse.
    *pAccel += m_pKeyframe->m_vecImpulse * 20.0f;
    m_pKeyframe->m_vecImpulse *= 0.95f;
    if (m_pKeyframe->m_vecImpulse.LengthSqr() < 0.1f) {
        m_pKeyframe->m_vecImpulse = vec3_origin;
    }
}

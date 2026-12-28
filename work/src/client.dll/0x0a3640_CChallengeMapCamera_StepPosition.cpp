// src: called by CChallengeMapCamera::Update (client.dll:0xa34b0)
#include "source2/client_dac_challenge_map_bevel.h"
#include "source2/client_dac_challenge_map_camera.h"

extern const Vector g_vecZero; // src: client.dll:0x104a900 (.data, three zeros); guess: name
extern ConVar dac_map_cursor_linear_friction;   // src: client.dll:0x1144df0 (registered at 0x4f50)
extern ConVar dac_map_cursor_constant_friction; // src: client.dll:0x1144e80 (registered at 0x4f90)
extern ConVar dac_map_bevel_max_force;          // src: client.dll:0x1144f10 (registered at 0x4fd0)

// src: public SDK mathlib/vector.h Vector::operator-
static inline Vector Negated(const Vector& v) { return Vector(-v.x, -v.y, -v.z); }

// client.dll:0xa3640
void CChallengeMapCamera::StepPosition(float flDeltaTime, Vector* pvPosition, Vector* pvVelocity) {
    Vector vMove = g_vecZero;
    if (!m_bDragging) {
        float flSqrDistance = GetSqrDistanceToBox(m_Bounds.m_vMaxs, m_Bounds.m_vMins, *pvPosition);
        float flSpeed = pvVelocity->Length();
        if (flSpeed > 0.0f) {
            float flDrop = (flSpeed * dac_map_cursor_linear_friction.GetFloat() + dac_map_cursor_constant_friction.GetFloat()) * flDeltaTime;
            flSpeed = Max(flSpeed - flDrop, 0.0f);
            *pvVelocity = Normalized(*pvVelocity) * flSpeed;
        }
        if (flSqrDistance > 0.0f) {
            Vector vClosest = GetClosestPoint(m_Bounds.m_vMaxs, m_Bounds.m_vMins, *pvPosition);
            Vector vNormal = Normalized(*pvPosition - vClosest);
            float flFraction = GetBevelFraction(flSqrDistance);
            float flOutward = vNormal.Dot(m_vVelocity);
            if (flOutward > 0.0f)
                *pvVelocity -= vNormal * flOutward * flFraction;
            *pvVelocity += Negated(vNormal) * flFraction * flDeltaTime * dac_map_bevel_max_force.GetFloat();
        }
        vMove = *pvVelocity * flDeltaTime;
    }
    *pvPosition += vMove;
    ClampToBounds(pvPosition);
}

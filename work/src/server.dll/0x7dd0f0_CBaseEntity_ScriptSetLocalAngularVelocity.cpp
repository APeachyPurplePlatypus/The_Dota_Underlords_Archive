// src: guess - server.dll:0x7dd0f0, sets CBaseEntity::m_vecAngVelocity at +0x418.
#include "source2/server_entities.h"
#include "source2/mathlib/vector_compare.h"

void CBaseEntity::ScriptSetLocalAngularVelocity(float pitch, float yaw, float roll)
{
    const QAngle angularVelocity(pitch, yaw, roll);
    if (m_vecAngVelocity != angularVelocity)
        m_vecAngVelocity = angularVelocity;
}

// src: Source SDK CPointAngularVelocitySensor::SampleAngularVelocity; called by Think (server.dll:0x913350)
#include "source2/server_point_angvel_sensor.h"
#include "source2/server_physics_object.h"
#include "source2/mathlib/vector_inlines.h"

void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles); // src: server.dll:0xb8c030

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

enum MoveType_t { MOVETYPE_VPHYSICS = 6 }; // src: public Source SDK const.h

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// src: Source SDK CBaseEntity::GetLastThink without a context
inline float GetLastThink(const CBaseEntity* pEntity) {
    return pEntity->m_nLastThinkTick * gpGlobals->m_flTickInterval;
}

// server.dll:0x913010 (827 B)
float CPointAngularVelocitySensor::SampleAngularVelocity(CBaseEntity* pEntity) {
    if (pEntity->m_MoveType == MOVETYPE_VPHYSICS) {
        IPhysicsObjectBody* pPhys = VPhysicsGetObject(pEntity);
        if (pPhys != nullptr) {
            Vector vecAngVelocity;
            vecAngVelocity = pPhys->GetAngularVelocity();

            QAngle angles;
            matrix3x4_t matTransform = pPhys->GetTransform();
            MatrixAngles(matTransform, angles);

            float dt = CurTime() - GetLastThink(this);
            if (dt == 0)
                dt = 0.1f;

            // HACK in the SDK too: the solver keeps a velocity on objects that do not turn
            Vector vecDelta(angles.x - m_lastOrientation.x, angles.y - m_lastOrientation.y, angles.z - m_lastOrientation.z);
            if (vecDelta.Length() / dt < vecAngVelocity.Length() * 0.01)
                return 0.0f;

            m_lastOrientation = angles;

            if (!m_bUseHelper) {
                return vecAngVelocity.Length();
            } else {
                Vector vecLine = m_vecAxis - m_pGameSceneNode->GetAbsOrigin();
                VectorNormalize(vecLine);

                Vector vecWorldAngVelocity;
                pPhys->LocalToWorldVector(&vecWorldAngVelocity, vecAngVelocity);
                float flDot = DotProduct(vecLine, vecWorldAngVelocity);
                return flDot;
            }
        }
    } else {
        QAngle vecAngVel = pEntity->m_vecAngVelocity;
        float flMax = MAX(fabsf(vecAngVel.x), fabsf(vecAngVel.y));
        return MAX(flMax, fabsf(vecAngVel.z));
    }
    return 0.0f;
}

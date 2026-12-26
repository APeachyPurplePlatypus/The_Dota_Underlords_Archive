// src: public Source SDK 2013 game/shared/gamemovement.cpp CGameMovement::DecayPunchAngle;
//      client.dll:0x858620 (997 B, 4 chunks), CPredictedQAngle::Get (0x7e1300) / GetForModify (0x7e9940),
//      vec3_angle (client.dll:0x111d0c0).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "source2/client_gamemovement.h"

extern QAngle vec3_angle; // src: client.dll:0x111d0c0 (global zero QAngle)

#define PUNCH_DAMPING 9.0f
#define PUNCH_SPRING_CONSTANT 65.0f

// Public SDK clamp macro form (tier0/basetypes.h): evaluates val in each branch.
#define DECAY_CLAMP(val, minVal, maxVal) (((val) > (maxVal)) ? (maxVal) : (((val) < (minVal)) ? (minVal) : (val)))

// Inline conversion matching CPredictedQAngle::operator const QAngle&().
static inline const QAngle& GetPredictedQAngle(const CPredictedQAngle& var)
{
    return var.Get();
}

static inline void InitPredictedQAngle(CPredictedQAngle& var, float x, float y, float z)
{
    QAngle& dst = var.GetForModify();
    dst.x = x;
    dst.y = y;
    dst.z = z;
}

static inline void AssignPredictedQAngle(CPredictedQAngle& var, const QAngle& val)
{
    QAngle& dst = var.GetForModify();
    QAngle tmp = val;
    dst = tmp;
}

// client.dll:0x858620 (997 B, 4 chunks)
void CGameMovement::DecayPunchAngle(void)
{
    if (player->m_Local.m_vecPunchAngle.Get().LengthSqr() > 0.001 ||
        player->m_Local.m_vecPunchAngleVel.Get().LengthSqr() > 0.001)
    {
        {
            QAngle cur = player->m_Local.m_vecPunchAngle.Get();
            const QAngle& vel = player->m_Local.m_vecPunchAngleVel.Get();
            float ft = gpGlobals->m_flFrameTime;
            float vx = vel.x, vy = vel.y, vz = vel.z;
            QAngle& dst = player->m_Local.m_vecPunchAngle.GetForModify();
            dst.x = vx * ft + cur.x;
            dst.y = vy * ft + cur.y;
            dst.z = vz * ft + cur.z;
        }

        float damping = 1 - (PUNCH_DAMPING * gpGlobals->m_flFrameTime);
        if (damping < 0)
            damping = 0;

        {
            QAngle vel = player->m_Local.m_vecPunchAngleVel.Get();
            float springForceMagnitude = PUNCH_SPRING_CONSTANT * gpGlobals->m_flFrameTime;
            springForceMagnitude = DECAY_CLAMP(springForceMagnitude, 0.f, 2.f);
            const QAngle& ang = player->m_Local.m_vecPunchAngle.Get();
            float ax = ang.x, ay = ang.y, az = ang.z;
            QAngle& dst = player->m_Local.m_vecPunchAngleVel.GetForModify();
            dst.x = vel.x * damping - ax * springForceMagnitude;
            dst.y = vel.y * damping - ay * springForceMagnitude;
            dst.z = vel.z * damping - az * springForceMagnitude;
        }

        InitPredictedQAngle(
            player->m_Local.m_vecPunchAngle,
            DECAY_CLAMP(GetPredictedQAngle(player->m_Local.m_vecPunchAngle).x, -89.f, 89.f),
            DECAY_CLAMP(GetPredictedQAngle(player->m_Local.m_vecPunchAngle).y, -179.f, 179.f),
            DECAY_CLAMP(GetPredictedQAngle(player->m_Local.m_vecPunchAngle).z, -89.f, 89.f)
        );
    }
    else
    {
        AssignPredictedQAngle(player->m_Local.m_vecPunchAngle, vec3_angle);
        AssignPredictedQAngle(player->m_Local.m_vecPunchAngleVel, vec3_angle);
    }
}

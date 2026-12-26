// src: public Source SDK 2013 game/shared/gamemovement.cpp CGameMovement::DecayPunchAngle;
//      server.dll:0x852820 (978 B, 194 insns), vec3_angle (server.dll:0x12557b0),
//      QAngle::operator!= (server.dll:0x0b4970, cross-FP /GL mathlib_vec_compare_precise.cpp; IPRA preserves r8/r9).
// Area: game | Canonical recipe: 14.29.30148 --profile valve /GL -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#include "source2/server_gamemovement.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"

extern QAngle vec3_angle;                            // src: server.dll:0x12557b0
bool operator!=(const QAngle& a, const QAngle& b);   // src: server.dll:0x0b4970

NETWORK_VAR_CHANGER_PATH_FIRST(CPlayerLocalData, m_vecPunchAngle)
NETWORK_VAR_CHANGER_PATH_FIRST(CPlayerLocalData, m_vecPunchAngleVel)

#define PUNCH_DAMPING 9.0f
#define PUNCH_SPRING_CONSTANT 65.0f
#define DECAY_CLAMP(val, minVal, maxVal) (((val) > (maxVal)) ? (maxVal) : (((val) < (minVal)) ? (minVal) : (val)))

// Adapts the plain QAngle field in CPlayerLocalData to Source 2 CNetworkQAngle member-assignment
// semantics (this evaluated before rhs; value copied to stack slot before QAngle::operator!=).
template <class Changer>
struct CNetworkQAngleField {
    QAngle m_Value;

    const QAngle& Set(const QAngle& val) {
        QAngle tmp = val;
        if (m_Value != tmp) {
            Changer::NetworkStateChanged(&m_Value);
            m_Value = tmp;
        }
        return m_Value;
    }

    const QAngle& operator=(const QAngle& val) { return Set(val); }

    void Init(float ix, float iy, float iz) {
        QAngle tmp;
        tmp.x = ix;
        tmp.y = iy;
        tmp.z = iz;
        Set(tmp);
    }
};

static inline CNetworkQAngleField<CPlayerLocalData_NetworkVar_m_vecPunchAngle>& PunchAngleVar(CBasePlayer* p) {
    return *static_cast<CNetworkQAngleField<CPlayerLocalData_NetworkVar_m_vecPunchAngle>*>(static_cast<void*>(&p->m_Local.m_vecPunchAngle));
}

static inline CNetworkQAngleField<CPlayerLocalData_NetworkVar_m_vecPunchAngleVel>& PunchAngleVelVar(CBasePlayer* p) {
    return *static_cast<CNetworkQAngleField<CPlayerLocalData_NetworkVar_m_vecPunchAngleVel>*>(static_cast<void*>(&p->m_Local.m_vecPunchAngleVel));
}

static inline QAngle ScaleQAngle(const QAngle& a, float fl) {
    QAngle r;
    r.x = a.x * fl;
    r.y = a.y * fl;
    r.z = a.z * fl;
    return r;
}

// server.dll:0x852820 (978 B)
void CGameMovement::DecayPunchAngle(void) {
    if (player->m_Local.m_vecPunchAngle.LengthSqr() > 0.001 ||
        player->m_Local.m_vecPunchAngleVel.LengthSqr() > 0.001) {
        QAngle ang = player->m_Local.m_vecPunchAngle;
        ang += ScaleQAngle(player->m_Local.m_vecPunchAngleVel, gpGlobals->m_flFrameTime);
        PunchAngleVar(player) = ang;

        QAngle vel = player->m_Local.m_vecPunchAngleVel;
        float damping = 1 - (PUNCH_DAMPING * gpGlobals->m_flFrameTime);
        if (damping < 0)
            damping = 0;
        vel *= damping;

        float springForceMagnitude = PUNCH_SPRING_CONSTANT * gpGlobals->m_flFrameTime;
        springForceMagnitude = DECAY_CLAMP(springForceMagnitude, 0.f, 2.f);
        vel -= ScaleQAngle(player->m_Local.m_vecPunchAngle, springForceMagnitude);
        PunchAngleVelVar(player) = vel;

        PunchAngleVar(player).Init(
            DECAY_CLAMP(player->m_Local.m_vecPunchAngle.x, -89.f, 89.f),
            DECAY_CLAMP(player->m_Local.m_vecPunchAngle.y, -179.f, 179.f),
            DECAY_CLAMP(player->m_Local.m_vecPunchAngle.z, -89.f, 89.f)
        );
    } else {
        PunchAngleVar(player) = vec3_angle;
        PunchAngleVelVar(player) = vec3_angle;
    }
}

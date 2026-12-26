// src: RTTI .?AVCBasePlayer@@ slot 419; public Source SDK game/server/player.cpp CBasePlayer::ViewPunch.
//      Uses cross-FP LTCG with mathlib_vec_compare_precise.cpp (0x0b4970 operator!=) so xmm6..xmm8 survive the compare.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"

extern ConVar sv_suppress_viewpunch;                 // src: server.dll:0x1280220
bool operator!=(const QAngle& a, const QAngle& b);   // src: server.dll:0x0b4970

NETWORK_VAR_CHANGER(CPlayerLocalData, m_vecPunchAngleVel)

inline QAngle ScaledAngles(const QAngle& angles, float flScale) {
    QAngle scaled;
    scaled.x = angles.x * flScale;
    scaled.y = angles.y * flScale;
    scaled.z = angles.z * flScale;
    return scaled;
}

inline QAngle SumOfAngles(QAngle sum, const QAngle& addend) {
    sum.x += addend.x;
    sum.y += addend.y;
    sum.z += addend.z;
    return sum;
}

// server.dll:0x7edb30 (251 B)
void CBasePlayer::ViewPunch(const QAngle& angleOffset) {
    if (sv_suppress_viewpunch.GetInt())
        return;

    if (IsInAVehicle())
        return;

    SetNetworkVar<CPlayerLocalData_NetworkVar_m_vecPunchAngleVel>(
        m_Local.m_vecPunchAngleVel,
        SumOfAngles(m_Local.m_vecPunchAngleVel, ScaledAngles(angleOffset, 20)));
}

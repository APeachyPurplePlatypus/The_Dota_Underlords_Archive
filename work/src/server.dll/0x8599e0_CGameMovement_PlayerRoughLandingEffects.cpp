// src: RTTI .?AVCDCGGameMovement@@ slot 62 = CGameMovement::PlayerRoughLandingEffects
//      (server.dll:0x8599e0, 346 B, 3 chunks; client.dll:0x85f3c0, 220 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp (server build adds RumbleEffect).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "include/gamemovement_netvars.h"
#include "../../include/source2/surface_game_props.h"

NETWORK_VAR_CHANGER(CPlayerLocalData, m_vecPunchAngle)

// src: server.dll:0x0b4970 (out-of-line QAngle::operator!=)
extern bool operator!=(const QAngle& a, const QAngle& b);

enum { PITCH = 0, YAW, ROLL }; // public SDK mathlib.h
enum { RUMBLE_FALL_LONG = 18, RUMBLE_FLAGS_NONE = 0 }; // public SDK rumble_shared.h

static inline void SetNetworkQAngle(QAngle& var, const QAngle& val)
{
    float x = val.x;
    float y = val.y;
    float z = val.z;
    QAngle tmp;
    tmp.x = x;
    tmp.y = y;
    tmp.z = z;
    if (var != tmp) {
        CPlayerLocalData_NetworkVar_m_vecPunchAngle::NetworkStateChanged(&var);
        var.x = x;
        var.y = y;
        var.z = z;
    }
}

void CGameMovement::PlayerRoughLandingEffects(float fvol)
{
    if (fvol > 0.0) {
        player->m_flStepSoundTime = 400;
        player->PlayStepSound(mv->GetAbsOrigin(), player->m_pSurfaceData, MAX(fvol, 0.1f), true);

        QAngle angPunch = player->m_Local.m_vecPunchAngle;
        angPunch[ROLL] = -player->m_Local.m_flFallVelocity * 0.013;

        if (angPunch[PITCH] > 8) {
            angPunch[PITCH] = 8;
        }
        SetNetworkQAngle(player->m_Local.m_vecPunchAngle, angPunch);

        if (fvol > 0.85f) {
            player->RumbleEffect(RUMBLE_FALL_LONG, 0, RUMBLE_FLAGS_NONE);
        }
    }
}

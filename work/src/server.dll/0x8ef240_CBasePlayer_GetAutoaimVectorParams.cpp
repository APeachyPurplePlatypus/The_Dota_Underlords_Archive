// src: public Source SDK game/server/player.cpp CBasePlayer::GetAutoaimVector(autoaim_params_t&);
//      server.dll:0x8ef240 (538 B, slot 512).
#define GAME_DLL
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_fog.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/networkvar.h"

extern const Vector vec3_invalid; // src: server.dll:0x1134bf0 (FLT_MAX, FLT_MAX, FLT_MAX)

// server.dll:0x8ef240 (538 B)
void CBasePlayer::GetAutoaimVectorParams(autoaim_params_t& params) {
    params.m_bAutoAimAssisting = false;
    params.m_bAutoAimTarget = false;
    params.m_hAutoAimEntity = CBaseHandle();
    params.m_vecAutoAimPoint = vec3_invalid;

    QAngle eyeAngles = Weapon_ShootAngles(0);
    if (!ShouldAutoaim() || params.m_fScale == 0.0f) {
        Vector forward;
        QAngle aimAngles(
            eyeAngles.x + m_Local.m_vecPunchAngle.x,
            eyeAngles.y + m_Local.m_vecPunchAngle.y,
            eyeAngles.z + m_Local.m_vecPunchAngle.z);
        AngleVectors(aimAngles, &forward, nullptr, nullptr);
        params.m_vecAutoAimDir = forward;
        return;
    }

    Vector vecSrc = Weapon_ShootPosition();
    Vector vecDeflection = AutoaimDeflection(vecSrc, params);
    (void)vecDeflection;

    if (!g_pGameRules->AllowAutoTargetCrosshair()) {
        m_fOnTarget = false;
    }

    if (EntityInstanceFromHandle(g_pEntityList, params.m_hAutoAimEntity) == nullptr) {
        Vector forward;
        QAngle aimAngles(
            eyeAngles.x + m_Local.m_vecPunchAngle.x,
            eyeAngles.y + m_Local.m_vecPunchAngle.y,
            eyeAngles.z + m_Local.m_vecPunchAngle.z);
        AngleVectors(aimAngles, &forward, nullptr, nullptr);
        params.m_vecAutoAimDir = forward;
    }
}

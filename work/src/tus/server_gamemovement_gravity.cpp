// src: RTTI .?AVCDCGGameMovement@@ slot 38 = CGameMovement::AddGravity (server.dll:0x8573f0, 247 B);
//      public Source SDK 2013 game/shared/gamemovement.cpp.
// Build scope: /GL LTCG group — gpGlobals (server.dll:0x125e630) is a module-internal global whose
// address is not taken, so LTCG schedules its load after sv_gravity.m_pParent (same as server_perform_fly_collision.cpp).
// Canonical recipe: game area (14.29.30148 --profile valve /GL -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../server.dll/include/gamemovement_netvars.h"
#include "include/server_gpglobals.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_vecBaseVelocity)
extern ConVar sv_gravity; // src: server.dll:0x1285e90 (m_pParent at 0x1285ec8)

static inline void SetBaseVelocityZ(Vector& var, float z)
{
    Vector temp = var;
    temp.z = z;
    if (var != temp) {
        CBaseEntity_NetworkVar_m_vecBaseVelocity::NetworkStateChanged(&var);
        var.x = temp.x;
        var.y = temp.y;
        var.z = z;
    }
}

// server.dll:0x8573f0 (247 B)
void CGameMovement::AddGravity()
{
    if (player->m_flWaterJumpTime) {
        return;
    }

    float ent_gravity = player->m_flGravity;
    if (ent_gravity == 0.0f) {
        ent_gravity = 1.0f;
    }

    mv->m_vecVelocity[2] -= (ent_gravity * sv_gravity.GetFloat() * gpGlobals->m_flFrameTime);
    mv->m_vecVelocity[2] += player->m_vecBaseVelocity[2] * gpGlobals->m_flFrameTime;

    SetBaseVelocityZ(player->m_vecBaseVelocity, 0.0f);

    CheckVelocity("AddGravity");
}

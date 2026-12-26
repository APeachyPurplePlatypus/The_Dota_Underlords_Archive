// src: RTTI .?AVCDCGGameMovement@@ slot 38 = CGameMovement::AddGravity (client.dll:0x85d180, 225 B);
//      public Source SDK 2013 game/shared/gamemovement.cpp.
// Build scope: /GL LTCG group — g_pClientGlobalVars (client.dll:0x105fa28) is a module-internal global whose
// address is not taken (same as client_set_globals.cpp).
// Canonical recipe: game area (14.29.30148 --profile valve /GL -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_gamemovement.h"

extern CGlobalVarsClient g_DefaultClientGlobalVars; // src: client.dll:0x10aac10
CGlobalVarsClient* g_pClientGlobalVars = &g_DefaultClientGlobalVars;

static inline void SetBaseVelocityZ(Vector& var, float z)
{
    Vector temp = var;
    temp.z = z;
    if (var != temp) {
        var.x = temp.x;
        var.y = temp.y;
        var.z = z;
    }
}

// client.dll:0x85d180 (225 B)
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

// src: RTTI .?AVCDCGGameMovement@@ slot 68 = CGameMovement::FinishDuck (server.dll:0x85a830, 871 B, 7 chunks).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp; /GL TU-internal g_pGameRules hoists its load above the ground-origin loop.
// Canonical recipe: game area (14.29.30148 --profile valve -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../server.dll/include/gamemovement_netvars.h"

CGameRules* g_pGameRules = nullptr; // src: server.dll:0x12b5fb8 (TU-internal under /GL)

void CGameMovement::FinishDuck(void)
{
    int i;

    AddFlag(player, FL_DUCKING);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucked>(player->m_Local.m_bDucked, true);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucking>(player->m_Local.m_bDucking, false);
    player->SetViewOffset(GetPlayerViewOffset(true));

    if (GameEntityFromHandle(player->m_hGroundEntity) != NULL) {
        for (i = 0; i < 3; i++) {
            Vector newOrigin = mv->GetAbsOrigin();
            newOrigin[i] -= (VEC_DUCK_HULL_MIN[i] - VEC_HULL_MIN[i]);
            mv->SetAbsOrigin(newOrigin);
        }
    } else {
        Vector hullSizeNormal;
        VectorSubtract(VEC_HULL_MAX, VEC_HULL_MIN, hullSizeNormal);
        Vector hullSizeCrouch;
        VectorSubtract(VEC_DUCK_HULL_MAX, VEC_DUCK_HULL_MIN, hullSizeCrouch);
        Vector viewDelta;
        VectorSubtract(hullSizeNormal, hullSizeCrouch, viewDelta);
        Vector newOrigin;
        VectorAdd(mv->GetAbsOrigin(), viewDelta, newOrigin);
        mv->SetAbsOrigin(newOrigin);
    }

    // See if we are stuck?
    FixPlayerCrouchStuck(true);

    // Recategorize position since ducking can change origin
    CategorizePosition();
}

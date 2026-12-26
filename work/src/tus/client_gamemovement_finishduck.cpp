// src: RTTI .?AVCDCGGameMovement@@ slot 68 = CGameMovement::FinishDuck (client.dll:0x85ffa0, 743 B, 3 chunks).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp; /GL TU-internal g_pGameRules hoists its load above the ground-origin loop (resolves w229 741/743 near-miss).
// Canonical recipe: game area (14.29.30148 --profile valve -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_gamemovement.h"
#include "../client.dll/include/w193_entity_lookup.h"

#define FL_DUCKING (1 << 1)

C_GameRules* g_pGameRules = nullptr; // src: client.dll g_pGameRules (TU-internal under /GL)

void CGameMovement::FinishDuck(void)
{
    int i;

    SetNetworkedValue(player->m_fFlags, player->m_fFlags | FL_DUCKING);
    SetNetworkedValue(player->m_Local.m_bDucked, true);
    SetNetworkedValue(player->m_Local.m_bDucking, false);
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

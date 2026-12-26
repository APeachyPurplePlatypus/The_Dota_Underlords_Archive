// src: RTTI .?AVCDCGGameMovement@@ slot 67 = CGameMovement::FinishUnDuck (server.dll:0x85a020, 1030 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp
#include "include/gamemovement_netvars.h"

void CGameMovement::FinishUnDuck()
{
    int i;
    trace_t trace;
    Vector newOrigin;

    VectorCopy(mv->GetAbsOrigin(), newOrigin);

    if (GameEntityFromHandle(player->m_hGroundEntity) != NULL) {
        for (i = 0; i < 3; i++) {
            newOrigin[i] += (VEC_DUCK_HULL_MIN[i] - VEC_HULL_MIN[i]);
        }
    } else {
        // If in air an letting go of crouch, make sure we can offset origin to make
        //  up for uncrouching
        Vector hullSizeNormal;
        VectorSubtract(VEC_HULL_MAX, VEC_HULL_MIN, hullSizeNormal);
        Vector hullSizeCrouch;
        VectorSubtract(VEC_DUCK_HULL_MAX, VEC_DUCK_HULL_MIN, hullSizeCrouch);
        Vector viewDelta;
        VectorSubtract(hullSizeNormal, hullSizeCrouch, viewDelta);
        viewDelta.Negate();
        VectorAdd(newOrigin, viewDelta, newOrigin);
    }

    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucked>(player->m_Local.m_bDucked, false);
    RemoveFlag(player, FL_DUCKING);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucking>(player->m_Local.m_bDucking, false);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bInDuckJump>(player->m_Local.m_bInDuckJump, false);
    player->SetViewOffset(GetPlayerViewOffset(false));
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_nDuckTimeMsecs>(player->m_Local.m_nDuckTimeMsecs, 0u);

    mv->SetAbsOrigin(newOrigin);

    // Recategorize position since ducking can change origin
    CategorizePosition();
}

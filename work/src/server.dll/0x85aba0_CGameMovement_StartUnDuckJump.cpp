// src: RTTI .?AVCDCGGameMovement@@ slot 72 = CGameMovement::StartUnDuckJump (server.dll:0x85aba0, 552 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp
#include "include/gamemovement_netvars.h"

void CGameMovement::StartUnDuckJump()
{
    AddFlag(player, FL_DUCKING);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucked>(player->m_Local.m_bDucked, true);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucking>(player->m_Local.m_bDucking, false);

    player->SetViewOffset(GetPlayerViewOffset(true));

    Vector hullSizeNormal;
    VectorSubtract(VEC_HULL_MAX, VEC_HULL_MIN, hullSizeNormal);
    Vector hullSizeCrouch;
    VectorSubtract(VEC_DUCK_HULL_MAX, VEC_DUCK_HULL_MIN, hullSizeCrouch);
    Vector viewDelta;
    VectorSubtract(hullSizeNormal, hullSizeCrouch, viewDelta);

    Vector out;
    VectorAdd(mv->GetAbsOrigin(), viewDelta, out);
    mv->SetAbsOrigin(out);

    // See if we are stuck?
    FixPlayerCrouchStuck(true);

    // Recategorize position since ducking can change origin
    CategorizePosition();
}

// src: RTTI .?AVCDCGGameMovement@@ slot 72 = CGameMovement::StartUnDuckJump (client.dll:0x860290, 432 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp; flags and ducking members are client networked variables
//      (stored only when they change).
#include "../../include/source2/client_gamemovement.h"

#define FL_DUCKING (1 << 1)

void CGameMovement::StartUnDuckJump()
{
    SetNetworkedValue(player->m_fFlags, player->m_fFlags | FL_DUCKING);
    SetNetworkedValue(player->m_Local.m_bDucked, true);
    SetNetworkedValue(player->m_Local.m_bDucking, false);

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

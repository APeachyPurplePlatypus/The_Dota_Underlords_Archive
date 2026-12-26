// src: RTTI .?AVCDCGGameMovement@@ slot 67 = CGameMovement::FinishUnDuck (client.dll:0x85f940, 860 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp
#include "../../include/source2/client_gamemovement.h"
#include "include/w193_entity_lookup.h"

#define FL_DUCKING (1 << 1)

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

    SetNetworkedValue(player->m_Local.m_bDucked, false);
    SetNetworkedValue(player->m_fFlags, player->m_fFlags & ~FL_DUCKING);
    SetNetworkedValue(player->m_Local.m_bDucking, false);
    SetNetworkedValue(player->m_Local.m_bInDuckJump, false);
    player->SetViewOffset(GetPlayerViewOffset(false));
    SetNetworkedValue(player->m_Local.m_nDuckTimeMsecs, 0u);

    mv->SetAbsOrigin(newOrigin);

    // Recategorize position since ducking can change origin
    CategorizePosition();
}

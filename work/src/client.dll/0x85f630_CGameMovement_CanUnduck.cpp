// src: RTTI .?AVCDCGGameMovement@@ slot 69 = CGameMovement::CanUnduck (client.dll:0x85f630, 782 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp
#include "../../include/source2/client_gamemovement.h"
#include "include/w193_entity_lookup.h"

bool CGameMovement::CanUnduck()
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

    bool saveducked = player->m_Local.m_bDucked;
    SetNetworkedValue(player->m_Local.m_bDucked, false);
    TracePlayerBBox(mv->GetAbsOrigin(), newOrigin, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, trace);
    SetNetworkedValue(player->m_Local.m_bDucked, saveducked);
    if (trace.m_bStartInSolid || (trace.m_flFraction != 1.0f))
        return false;

    return true;
}

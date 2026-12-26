// src: RTTI .?AVCDCGGameMovement@@ vtable slot 73 (client.dll:0x85fd30, 619 B), Source SDK gamemovement.cpp FinishUnDuckJump.
// View vectors come from C_GameRules::GetViewVectors (slot 39) or g_DefaultViewVectors when there are no game rules.
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "include/w182_gamemovement.h"

#define FL_DUCKING (1 << 1)

void CGameMovement::FinishUnDuckJump(trace_t& trace)
{
    Vector vecNewOrigin;
    VectorCopy(mv->GetAbsOrigin(), vecNewOrigin);

    // Up for uncrouching.
    Vector hullSizeNormal;
    VectorSubtract(VEC_HULL_MAX, VEC_HULL_MIN, hullSizeNormal);
    Vector hullSizeCrouch;
    VectorSubtract(VEC_DUCK_HULL_MAX, VEC_DUCK_HULL_MIN, hullSizeCrouch);
    Vector viewDelta;
    VectorSubtract(hullSizeNormal, hullSizeCrouch, viewDelta);

    float flDeltaZ = viewDelta.z;
    viewDelta.z *= trace.m_flFraction;
    flDeltaZ -= viewDelta.z;

    SetNetworkedValue(player->m_fFlags, player->m_fFlags & ~FL_DUCKING);
    SetNetworkedValue(player->m_Local.m_bDucked, false);
    SetNetworkedValue(player->m_Local.m_bDucking, false);
    SetNetworkedValue(player->m_Local.m_bInDuckJump, false);
    SetNetworkedValue(player->m_Local.m_nDuckTimeMsecs, 0u);
    SetNetworkedValue(player->m_Local.m_nDuckJumpTimeMsecs, 0u);
    SetNetworkedValue(player->m_Local.m_nJumpTimeMsecs, 0u);

    Vector vecViewOffset = GetPlayerViewOffset(false);
    vecViewOffset.z -= flDeltaZ;
    player->SetViewOffset(vecViewOffset);

    VectorSubtract(vecNewOrigin, viewDelta, vecNewOrigin);
    mv->SetAbsOrigin(vecNewOrigin);

    // Recategorize position since ducking can change origin.
    CategorizePosition();
}

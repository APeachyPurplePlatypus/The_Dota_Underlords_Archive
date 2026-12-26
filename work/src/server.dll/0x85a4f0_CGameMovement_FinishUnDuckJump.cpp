// src: RTTI .?AVCDCGGameMovement@@ vtable slot 73 (server.dll:0x85a4f0), Source SDK gamemovement.cpp FinishUnDuckJump.
// View vectors come from CGameRules::GetViewVectors (slot 39) or g_DefaultViewVectors when there are no game rules.
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "include/gamemovement_netvars.h"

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

    RemoveFlag(player, FL_DUCKING);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucked>(player->m_Local.m_bDucked, false);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucking>(player->m_Local.m_bDucking, false);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_bInDuckJump>(player->m_Local.m_bInDuckJump, false);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_nDuckTimeMsecs>(player->m_Local.m_nDuckTimeMsecs, 0u);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_nDuckJumpTimeMsecs>(player->m_Local.m_nDuckJumpTimeMsecs, 0u);
    SetNetworkVar<CPlayerLocalData_NetworkVar_m_nJumpTimeMsecs>(player->m_Local.m_nJumpTimeMsecs, 0u);

    Vector vecViewOffset = GetPlayerViewOffset(false);
    vecViewOffset.z -= flDeltaZ;
    player->SetViewOffset(vecViewOffset);

    VectorSubtract(vecNewOrigin, viewDelta, vecNewOrigin);
    mv->SetAbsOrigin(vecNewOrigin);

    // Recategorize position since ducking can change origin.
    CategorizePosition();
}

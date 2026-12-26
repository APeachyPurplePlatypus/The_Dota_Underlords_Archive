// src: RTTI .?AVCDCGGameMovement@@ slot 71 = CGameMovement::CanUnDuckJump (server.dll:0x85af90, 344 B).
//      Body: public Source SDK game/shared/gamemovement.cpp; m_bDucked is assigned as a networked variable.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/gamemovement_netvars.h"

bool CGameMovement::CanUnDuckJump(trace_t& trace)
{
    // Trace down to the stand position and see if we can stand.
    Vector vecEnd(mv->GetAbsOrigin());
    vecEnd.z -= 36.0f; // This will have to change if bounding hull change!
    TracePlayerBBox(mv->GetAbsOrigin(), vecEnd, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, trace);
    if (trace.m_flFraction < 1.0f) {
        // Find the endpoint.
        vecEnd.z = mv->GetAbsOrigin().z + (-36.0f * trace.m_flFraction);

        // Test a normal hull.
        trace_t traceUp;
        bool bWasDucked = player->m_Local.m_bDucked;
        SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucked>(player->m_Local.m_bDucked, false);
        TracePlayerBBox(vecEnd, vecEnd, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, traceUp);
        SetNetworkVar<CPlayerLocalData_NetworkVar_m_bDucked>(player->m_Local.m_bDucked, bWasDucked);
        if (!traceUp.m_bStartInSolid)
            return true;
    }

    return false;
}

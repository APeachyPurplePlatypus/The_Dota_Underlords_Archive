// src: RTTI .?AVCDCGGameMovement@@ slot 31 = CGameMovement::StayOnGround (client.dll:0x85a060, server.dll:0x854330;
//      439 B each). Body: public Source SDK game/shared/gamemovement.cpp; the slope limit is the virtual at slot 13
//      (0.707) instead of the SDK's constant 0.7.
// Server build of work/src/client.dll/0x85a060_CGameMovement_StayOnGround.cpp (same text, server entity classes).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include <math.h>

#include "../../include/source2/server_gamemovement.h"

void CGameMovement::StayOnGround(void)
{
    trace_t trace;
    Vector start(mv->GetAbsOrigin());
    Vector end(mv->GetAbsOrigin());
    start.z += 2;
    end.z -= player->m_Local.m_flStepSize; // SDK: player->GetStepSize()

    // See how far up we can go without getting stuck

    TracePlayerBBox(mv->GetAbsOrigin(), start, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, trace);
    start = trace.m_vEndPos;

    // using trace.startsolid is unreliable here, it doesn't get set when
    // tracing bounding box vs. terrain

    // Now trace down from a known safe position
    TracePlayerBBox(start, end, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, trace);
    if (trace.m_flFraction > 0.0f &&                  // must go somewhere
        trace.m_flFraction < 1.0f &&                  // must hit something
        !trace.m_bStartInSolid &&                     // can't be embedded in a solid
        trace.m_vHitNormal[2] >= GetStandableNormalZ()) // can't hit a steep slope that we can't stand on anyway
    {
        float flDelta = fabs(mv->GetAbsOrigin().z - trace.m_vEndPos.z);

        // This is incredibly hacky. The real problem is that trace returning that strange value we can't network over.
        if (flDelta > 0.5f * COORD_RESOLUTION) {
            mv->SetAbsOrigin(trace.m_vEndPos);
        }
    }
}

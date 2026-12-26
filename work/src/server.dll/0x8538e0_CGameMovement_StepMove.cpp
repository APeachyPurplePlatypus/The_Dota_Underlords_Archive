// src: RTTI .?AVCDCGGameMovement@@ vtable slot 81 (server.dll:0x8538e0), Source SDK gamemovement.cpp StepMove;
// same body as client.dll:0x859610, built against the server player (CPlayerLocalData m_bAllowAutoMovement +0xa8, m_flStepSize +0xa4).
// the solid mask is 64-bit (passed with `mov r9,rax`); CategorizePosition takes one argument.
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "include/w182_gamemovement.h"

#define DIST_EPSILON (0.03125f)

void CGameMovement::StepMove(Vector& vecDestination, trace_t& trace)
{
    // Try sliding forward both on ground and up 16 pixels; take the move that goes farthest.
    Vector vecPos, vecVel;
    VectorCopy(mv->GetAbsOrigin(), vecPos);
    VectorCopy(mv->m_vecVelocity, vecVel);

    Vector vecEndPos;
    VectorCopy(vecDestination, vecEndPos);

    // Slide move down.
    TryPlayerMove(&vecEndPos, &trace);

    // Down results.
    Vector vecDownPos, vecDownVel;
    VectorCopy(mv->GetAbsOrigin(), vecDownPos);
    VectorCopy(mv->m_vecVelocity, vecDownVel);

    // Reset original values.
    mv->SetAbsOrigin(vecPos);
    VectorCopy(vecVel, mv->m_vecVelocity);

    // Move up a stair height.
    VectorCopy(mv->GetAbsOrigin(), vecEndPos);
    if (player->m_Local.m_bAllowAutoMovement) {
        vecEndPos.z += player->m_Local.m_flStepSize + DIST_EPSILON;
    }

    TracePlayerBBox(mv->GetAbsOrigin(), vecEndPos, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, trace);
    if (!trace.m_bStartInSolid) {
        mv->SetAbsOrigin(trace.m_vEndPos);
    }

    // Slide move up.
    TryPlayerMove(nullptr, nullptr);

    // Move down a stair (attempt to).
    VectorCopy(mv->GetAbsOrigin(), vecEndPos);
    if (player->m_Local.m_bAllowAutoMovement) {
        vecEndPos.z -= player->m_Local.m_flStepSize + DIST_EPSILON * 2;
    }

    TracePlayerBBox(mv->GetAbsOrigin(), vecEndPos, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, trace);

    // If we are not on the ground any more then use the original movement attempt.
    if (trace.m_vHitNormal.z < GetStandableNormalZ()) {
        mv->SetAbsOrigin(vecDownPos);
        VectorCopy(vecDownVel, mv->m_vecVelocity);
        float flStepDist = mv->GetAbsOrigin().z - vecPos.z;
        if (flStepDist > 0.0f) {
            mv->m_outStepHeight += flStepDist;
        }
        return;
    }

    // If the trace ended up in empty space, copy the end over to the origin.
    if (!trace.m_bStartInSolid) {
        mv->SetAbsOrigin(trace.m_vEndPos);
    }

    // Copy this origin to up.
    Vector vecUpPos;
    VectorCopy(mv->GetAbsOrigin(), vecUpPos);

    // Decide which one went farther.
    float flDownDist = (vecDownPos.x - vecPos.x) * (vecDownPos.x - vecPos.x) + (vecDownPos.y - vecPos.y) * (vecDownPos.y - vecPos.y);
    float flUpDist = (vecUpPos.x - vecPos.x) * (vecUpPos.x - vecPos.x) + (vecUpPos.y - vecPos.y) * (vecUpPos.y - vecPos.y);
    if (flDownDist > flUpDist) {
        mv->SetAbsOrigin(vecDownPos);
        VectorCopy(vecDownVel, mv->m_vecVelocity);
    } else {
        // Copy z value from slide move.
        mv->m_vecVelocity.z = vecDownVel.z;
    }

    float flStepDist = mv->GetAbsOrigin().z - vecPos.z;
    if (flStepDist > 0) {
        mv->m_outStepHeight += flStepDist;
    }
}

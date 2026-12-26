// src: Source SDK nav_generate.cpp CheckCliff (same body: step one GenerationStepSize along a NavDirType,
//      TraceAdjacentNode(0, from, to, &trace, DeathDrop * 10), drop > CliffHeight (300) is a cliff, and an
//      exhaustive re-check from the trace end for EAST/SOUTH steps within StepHeight (18)).
// Reconstructed Source 2 server CheckCliff (server.dll:0xa0fd10, 323 B); free function in this build
// (the position arrives in rcx and TraceAdjacentNode takes the depth in ecx, no CNavMesh this).
// Area: game | Canonical recipe: 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast.

#include <math.h>

#include "include/w175_gametrace.h"

enum NavDirType {
    NORTH = 0,
    EAST = 1,
    SOUTH = 2,
    WEST = 3,
    NUM_DIRECTIONS
};

const float StepHeight = 18.0f;   // src: server.dll:0xfb63a8
const float DeathDrop = 400.0f;   // src: server.dll:0xfb6530 holds DeathDrop * 10
const float CliffHeight = 300.0f; // src: server.dll:0xfb649c

extern float GenerationStepSize; // src: server.dll:0x1136160 (25.0f)

// src: server.dll:0xa09710
bool TraceAdjacentNode(int depth, const Vector& start, const Vector& end, trace_t* trace, float zLimit);

inline void AddDirectionVector(Vector* v, NavDirType dir, float amount) {
    switch (dir) {
    case NORTH:
        v->y -= amount;
        return;
    case SOUTH:
        v->y += amount;
        return;
    case EAST:
        v->x += amount;
        return;
    case WEST:
        v->x -= amount;
        return;
    }
}

// server.dll:0xa0fd10 (323 B)
bool CheckCliff(const Vector* fromPos, NavDirType dir, bool bExhaustive) {
    Vector toPos;
    toPos.x = fromPos->x;
    toPos.y = fromPos->y;
    toPos.z = fromPos->z;
    AddDirectionVector(&toPos, dir, GenerationStepSize);

    trace_t trace;
    // trace a step's height above the ground to the destination point
    if (TraceAdjacentNode(0, *fromPos, toPos, &trace, DeathDrop * 10) && !trace.m_bStartInSolid) {
        float deltaZ = fromPos->z - trace.m_vEndPos.z;
        if (deltaZ > CliffHeight) // fall is too big and might kill you
        {
            return true;
        }
        // it's possible that we're on a step that has a cliff on the other side
        else if ((dir == EAST || dir == SOUTH) && fabs(deltaZ) < StepHeight && bExhaustive) {
            return CheckCliff(&trace.m_vEndPos, dir, false);
        }
    }

    return false;
}

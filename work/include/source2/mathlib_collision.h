#pragma once
// src: Source 2 mathlib / collisionutils (server.dll:0xb95150, client.dll:0xae42d0, 309 B, 2x exact-refs)
// Reconstructed Source 2 ray-box intersection types and declarations.

#include <stdint.h>
#include "mathlib_types.h"

struct BoxTraceInfo_t {
    float t1;
    float t2;
    int32_t hitside;
    bool startsolid;
};
static_assert(sizeof(BoxTraceInfo_t) == 0x10, "BoxTraceInfo_t size");

bool IntersectRayWithBox(
    const Vector& vecRayStart,
    const Vector& vecRayDelta,
    const Vector& boxMins,
    const Vector& boxMaxs,
    float flTolerance,
    BoxTraceInfo_t* pTrace);

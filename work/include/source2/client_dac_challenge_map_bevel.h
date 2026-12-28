#pragma once
// The soft border around the box of the world map's camera
#include <math.h>
#include "client_entities.h" // before mathlib/vector.h
#include "mathlib/vector_inlines.h"
#include "tier0/basetypes.h"
#include "tier1/convar.h"

extern ConVar dac_map_square_bevel_size;        // src: client.dll:0x1144fa0 (registered at 0x5010)

float CalcSqrDistanceToAABB(const Vector& mins, const Vector& maxs, const Vector& point); // src: client.dll:0xad6e50 (public SDK name)
void CalcClosestPointOnAABB(const Vector& mins, const Vector& maxs, const Vector& point, Vector& closestOut); // src: public SDK; client.dll:0xad6820
float VectorNormalize(Vector& v); // src: client.dll:0xadd1d0

// src: public SDK mathlib/vector.h Vector::Normalized
// Expanded in client.dll:0xa5590, 0xa3640 and 0xa4a40, as the three below
inline Vector Normalized(const Vector& v) {
    Vector norm = v;
    VectorNormalize(norm);
    return norm;
}

// guess: names of the three. The boxes are passed by value: the shipped callers copy both corners and the point
inline float GetSqrDistanceToBox(Vector vMaxs, Vector vMins, Vector vPoint) { return CalcSqrDistanceToAABB(vMins, vMaxs, vPoint); }

inline Vector GetClosestPoint(Vector vMaxs, Vector vMins, Vector vPoint) {
    Vector vClosest;
    CalcClosestPointOnAABB(vMins, vMaxs, vPoint, vClosest);
    return vClosest;
}

// 0 at the box, 1 at the end of the bevel around it
inline float GetBevelFraction(float flSqrDistance) {
    if (flSqrDistance < 0.0f)
        return 0.0f;
    float flFraction = sqrtf(flSqrDistance) * (1.0f / dac_map_square_bevel_size.GetFloat());
    return flFraction < 0.0f ? 0.0f : Min(flFraction, 1.0f);
}

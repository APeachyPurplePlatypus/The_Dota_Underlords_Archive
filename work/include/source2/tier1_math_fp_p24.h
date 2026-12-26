#pragma once
// src: imp:vstdlib.dll!RandomFloat;
//      verified against server.dll:0xbffe80 & client.dll:0xc23690.
// Standalone Source 2 paired /fp:fast Tier1 random-range & mathlib header
// (reads frozen mathlib_types.h 100% read-only; zero pad virtuals, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"

extern "C" {
__declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal); // src: imp:vstdlib.dll!RandomFloat
}

// 1. CRandomFloatRange::Sample (server:0xbffe80 / client:0xc23690; 49 B x2, exact-refs)
struct CRandomFloatRange {
    float m_flBase;  // +0x00
    float m_flRange; // +0x04

    float Sample() const; // 49 B x2, exact-refs
};
static_assert(sizeof(CRandomFloatRange) == 0x08, "CRandomFloatRange size");

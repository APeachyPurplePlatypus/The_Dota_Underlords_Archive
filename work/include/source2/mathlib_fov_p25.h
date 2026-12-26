#pragma once
// src: imp:tier0.dll!V_tanf, imp:tier0.dll!V_atanf;
//      verified against client.dll:0xae5e40 (58 B, exact-refs).
// Standalone Source 2 client /fp:fast camera FOV aspect-scaling helper
// (zero frozen-header edits, zero shadow structs, zero pad virtuals).

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) float V_tanf(float x);  // src: imp:tier0.dll!V_tanf
__declspec(dllimport) float V_atanf(float x); // src: imp:tier0.dll!V_atanf
}

float ScaleFOVByAspect(float flFovDeg, float flAspect); // client.dll:0xae5e40 (58 B, exact-refs)

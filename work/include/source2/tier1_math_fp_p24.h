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
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
__declspec(dllimport) char* V_strtok(char* str, const char* delim);               // src: imp:tier0.dll!V_strtok
__declspec(dllimport) float V_atofloat32(const char* pString);                    // src: imp:tier0.dll!V_atofloat32
}

// 1. CRandomFloatRange::Sample (server:0xbffe80 / client:0xc23690; 49 B x2, exact-refs)
struct CRandomFloatRange {
    float m_flBase;  // +0x00
    float m_flRange; // +0x04

    float Sample() const; // 49 B x2, exact-refs
};
static_assert(sizeof(CRandomFloatRange) == 0x08, "CRandomFloatRange size");

// Parses "min,max" into {min, max - min} (single value yields range 0).
// guess: name. src: client.dll:0xc236d0 (191 B, 4 chunks).
CRandomFloatRange ParseRandomFloatRange(const char* pStr);

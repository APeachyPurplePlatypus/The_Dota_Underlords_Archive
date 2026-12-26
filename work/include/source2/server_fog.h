#pragma once
// src: Source 2 server entity I/O & fog helpers (server.dll:0x3ca740, 0x792830, 0xb88db0)

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars);
__declspec(dllimport) float V_atofloat32(const char* pString);
}

void UTIL_StringToFloatArray(float* pVector, int count, const char* pString);
void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up);

// ChangeAccessorFieldPathIndex_t moved to networkvar.h (included through client_entities.h), unchanged.

#include "variant.h" // CVariant, inputdata_t (rt1 2026-11-29: the plain structs that were here are the real types now)

#pragma once
// src: RTTI .?AVCTimeOfDayStaticKeyValues@@; method names from the script class description (server.dll:0x3b95f0 /
//      client.dll:0x278a90); size 0x4b0 from the deleting destructors server.dll:0x3ba360 / client.dll:0x279800.

#include <stddef.h>

#include "color.h"
#include "mathlib/vector.h"
#include "simd_token_map.h"
#include "tier1_containers.h"

class CTimeOfDayStaticKeyValues {
public:
    CTimeOfDayStaticKeyValues();
    virtual ~CTimeOfDayStaticKeyValues();

    // Numbers and colors that are stored as text are converted on lookup.
    float GetFloat(CUtlStringToken tok, float flDefault);             // server.dll:0x3babb0 / client.dll:0x27a050
    bool GetBoolean(CUtlStringToken tok, bool bDefault);              // server.dll:0x3badb0 / client.dll:0x27a250
    int GetInt(CUtlStringToken tok, int nDefault);                    // server.dll:0x3badd0 / client.dll:0x27a270
    float GetNumber(CUtlStringToken tok, float flDefault);            // server.dll:0x3bafc0 / client.dll:0x27a460
    Vector GetColor(CUtlStringToken tok, const Vector& vDefault);     // server.dll:0x3bb2b0 / client.dll:0x27a750
    Vector GetVector(CUtlStringToken tok, const Vector& vDefault);    // server.dll:0x3bb560 / client.dll:0x27aa00
    QAngle GetAngle(CUtlStringToken tok, const QAngle& angDefault);   // server.dll:0x3bb5a0 / client.dll:0x27ab40
    const char* GetString(CUtlStringToken tok, const char* pDefault); // server.dll:0x3bb6e0 / client.dll:0x27ac80

private:
    CSimdTokenMap<float> m_Floats;            // +0x010
    CSimdTokenMap<int> m_Ints;                // +0x0a0
    CSimdTokenMap<Color> m_Colors;            // +0x130
    CSimdTokenMap<Vector> m_Vectors;          // +0x1c0
    CSimdTokenMap<QAngle> m_Angles;           // +0x2d0
    CSimdTokenMap<CUtlSymbolLarge> m_Strings; // +0x3e0
};
static_assert(sizeof(CTimeOfDayStaticKeyValues) == 0x4b0, "CTimeOfDayStaticKeyValues size");

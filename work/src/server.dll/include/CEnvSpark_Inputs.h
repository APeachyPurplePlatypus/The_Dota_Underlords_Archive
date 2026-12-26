#pragma once
// src: RTTI (.?AVCEnvSpark@@ in server.dll); schema (work/schemas/server.dll.json: CEnvSpark 0x478 [5 fields],
//      base CPointEntity 0x440); str ("InputStartSpark", "InputStopSpark", "SparkThink"); datadesc at server.dll:0x834a65.
// Own copy of the CEnvSpark layout so the input handlers can be declared (the shared server_env_spark.h is frozen).
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

class CEnvSpark : public CPointEntity {
public:
    static void SparkThink(); // src: str "SparkThink" server.dll:0x835240

    void InputStartSpark(inputdata_t& inputdata); // server.dll:0x8354e0 (122 B)

    float m_flDelay;          // +0x440
    int32_t m_nMagnitude;     // +0x444
    int32_t m_nTrailLength;   // +0x448
    int32_t m_nType;          // +0x44c
    CEntityOutput m_OnSpark;  // +0x450
};
static_assert(offsetof(CEnvSpark, m_OnSpark) == 0x450, "CEnvSpark::m_OnSpark");
static_assert(sizeof(CEnvSpark) == 0x478, "CEnvSpark size");

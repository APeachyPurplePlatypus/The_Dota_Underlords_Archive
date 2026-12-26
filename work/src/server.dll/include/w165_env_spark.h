#pragma once
// src: RTTI (.?AVCEnvSpark@@ in server.dll); schema (work/schemas/server.dll.json: CEnvSpark 0x478 [5 fields],
//      base CPointEntity 0x440); datadesc at server.dll:0x834a65 ("InputStartSpark", "InputStopSpark",
//      "InputToggleSpark", "InputSparkOnce", "SparkThink"); Source SDK env_spark.cpp.
// Own declaration (the shared server_env_spark.h is frozen and CEnvSpark_Inputs.h belongs to another worker).
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

#define TICK_NEVER_THINK (-1)

class CEnvSpark : public CPointEntity {
public:
    static void SparkThink(); // src: str "SparkThink" server.dll:0x835240

    void InputToggleSpark(inputdata_t& inputdata); // server.dll:0x8355b0

    void StartSpark() {
        SetThink(&CEnvSpark::SparkThink, 0.0f, nullptr, nullptr);
        SetNextThink(!gpGlobals ? 0.0f : gpGlobals->GetCurTime(), nullptr);
    }
    void StopSpark() { SetThink(nullptr, 0.0f, nullptr, nullptr); }

    // CBaseEntity::GetNextThink (not declared by the shared CBaseEntity).
    float GetNextThink() const {
        if (m_nNextThinkTick == TICK_NEVER_THINK)
            return TICK_NEVER_THINK;
        return m_nNextThinkTick * gpGlobals->m_flTickInterval;
    }

    float m_flDelay;          // +0x440
    int32_t m_nMagnitude;     // +0x444
    int32_t m_nTrailLength;   // +0x448
    int32_t m_nType;          // +0x44c
    CEntityOutput m_OnSpark;  // +0x450
};
static_assert(offsetof(CEnvSpark, m_flDelay) == 0x440, "CEnvSpark::m_flDelay");
static_assert(offsetof(CEnvSpark, m_OnSpark) == 0x450, "CEnvSpark::m_OnSpark");

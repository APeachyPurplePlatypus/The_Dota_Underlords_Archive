// src: RTTI - CToolClientSimulationAPI (client.dll:0x8a06e0, 131 B)
// src: guess - computes tick interval multiplier relative to 60 Hz, clamped to [1, 3]
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <math.h>
#include <stddef.h>
#include <stdint.h>

// src: guess - CGlobalVarsBase subset (interval_per_tick at +0x1c)
struct CGlobalVarsBase {
    float m_flRealTime;
    int32_t m_iFrameCount;
    float m_flAbsFrameTime;
    float m_flAbsFrameStartTimeStdDev;
    float m_flCurTime;
    float m_flFrameTime;
    int32_t m_iMaxClients;
    float m_flTickInterval; // +0x1c
};
static_assert(offsetof(CGlobalVarsBase, m_flTickInterval) == 0x1c, "m_flTickInterval");

// src: guess - secondary engine interface at g_pEngineClient + 0x08 (GetTickInterval at slot 13, +0x68)
class IEngineTickInfo {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual float GetTickInterval() = 0; // +0x68
};

// src: guess - primary interface at g_pEngineClient + 0x00
class IEnginePrimary {
public:
    virtual void QueryInterface() = 0;
};

// src: guess - CEngineClient holder using multiple inheritance (secondary interface at +0x08)
class CEngineClientHolder : public IEnginePrimary, public IEngineTickInfo {
};

extern CGlobalVarsBase* g_pGlobals;      // src: client.dll:0x105fa28
extern CEngineClientHolder* g_pEngine;   // src: client.dll:0x1183018

static inline float ReadTickInterval() {
    float flInterval = g_pGlobals->m_flTickInterval;
    if (flInterval == 0.0f) {
        return g_pEngine->GetTickInterval();
    }
    return flInterval;
}

static inline int32_t ClampInt(int32_t nVal, int32_t nMin, int32_t nMax) {
    int32_t nClamped = nVal > nMax ? nMax : nVal;
    return nClamped < nMin ? nMin : nClamped;
}

class CToolClientSimulationAPI {
public:
    // src: guess - returns clamp(static_cast<int>(floorf(tickInterval * 60.0f + 0.5f)), 1, 3)
    int32_t GetTickIntervalMultiplier();
};

int32_t CToolClientSimulationAPI::GetTickIntervalMultiplier() {
    return ClampInt(static_cast<int32_t>(floorf(ReadTickInterval() * 60.0f + 0.5f)), 1, 3);
}

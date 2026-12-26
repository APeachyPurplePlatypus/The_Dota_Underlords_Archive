#pragma once
// src: RTTI (.?AVCLogicTimer@@ in server.dll); datadesc registration at server.dll:0x87e9d0
//      (str "StartDisabled", "m_flInitialDelay", "m_flRefireTime", "m_bUpDownState", "m_iUseRandomTime",
//       "m_flLowerRandomBound", "m_flUpperRandomBound", "m_OnTimer", "m_OnTimerHigh", "m_OnTimerLow").
// Own header (no schema entry exists for this class): layout read from the datadesc offsets 0x4b8..0x4d0.
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

class ILogicTimerRandomStream {
public:
    virtual void Rnd0();
    virtual float RandomFloat(float flMin, float flMax); // slot 1 (+0x08)
};
extern ILogicTimerRandomStream* g_pLogicTimerRandomStream; // src: server.dll:0x11a6f38

class CLogicTimer : public CBaseEntity {
public:
    void InputResetTimer(inputdata_t& inputdata); // server.dll:0x87f900 (161 B, chained)
    void InputEnable(inputdata_t& inputdata);     // server.dll:0x87f690 (156 B)

    CEntityOutput m_OnTimer;        // +0x440
    CEntityOutput m_OnTimerHigh;    // +0x468
    CEntityOutput m_OnTimerLow;     // +0x490
    int32_t m_bDisabled;            // +0x4b8 (StartDisabled)
    float m_flInitialDelay;         // +0x4bc
    float m_flRefireTime;           // +0x4c0
    int32_t m_bUpDownState;         // +0x4c4
    int32_t m_iUseRandomTime;       // +0x4c8
    float m_flLowerRandomBound;     // +0x4cc
    float m_flUpperRandomBound;     // +0x4d0
};
static_assert(offsetof(CLogicTimer, m_bDisabled) == 0x4b8, "CLogicTimer::m_bDisabled");
static_assert(offsetof(CLogicTimer, m_flUpperRandomBound) == 0x4d0, "CLogicTimer::m_flUpperRandomBound");

#pragma once
// logic_timer. src: RTTI .?AVCTimerEntity@@; schema CTimerEntity (server.dll); public Source SDK game/server/logicentities.cpp
#include "server_entities.h"

class CTimerEntity : public CLogicalEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x87fb40 (419 B)
    void ResetTimer(); // expanded in FireTimer
    void FireTimer();  // server.dll:0x87f4b0 (476 B)

    CEntityOutput m_OnTimer;     // +0x440
    CEntityOutput m_OnTimerHigh; // +0x468
    CEntityOutput m_OnTimerLow;  // +0x490
    int32_t m_iDisabled;         // +0x4b8
    float m_flInitialDelay;      // +0x4bc
    float m_flRefireTime;        // +0x4c0
    bool m_bUpDownState;         // +0x4c4
    int32_t m_iUseRandomTime;    // +0x4c8
    float m_flLowerRandomBound;  // +0x4cc
    float m_flUpperRandomBound;  // +0x4d0
};
static_assert(offsetof(CTimerEntity, m_iDisabled) == 0x4b8, "CTimerEntity::m_iDisabled");
static_assert(offsetof(CTimerEntity, m_flUpperRandomBound) == 0x4d0, "CTimerEntity::m_flUpperRandomBound");

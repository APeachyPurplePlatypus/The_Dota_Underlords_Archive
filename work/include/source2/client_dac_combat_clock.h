#pragma once
// The time within the fight that the client plays.
// src: client.dll:0x69b8a0 (out of line; expanded in the combat event handlers 0x67bd30 and 0x67ce00).
// guess: every name here except the global variables object.
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

// Only the members read here; the object is made by the match UI. src: client.dll:0x115a7e8
struct DACCombatClock_t {
    uint8_t m_Unk00[0x1c];   // RULE-EXCEPTION: filler-member, not read here
    float m_flStartTime;     // +0x1c
    uint32_t m_nUnk20;       // +0x20 not read here
    float m_flTimeOffset;    // +0x24
    uint8_t m_Unk28[0x08];   // RULE-EXCEPTION: filler-member, not read here
    bool m_bFinished;        // +0x30 guess: name (as in 0x62cce0_C_DAC_NPC_AnimState_PostCombat_Celebration_Update.cpp)
    float m_flPausedTime;    // +0x34 negative while the clock runs
};
static_assert(offsetof(DACCombatClock_t, m_flStartTime) == 0x1c, "DACCombatClock_t::m_flStartTime");
static_assert(offsetof(DACCombatClock_t, m_flPausedTime) == 0x34, "DACCombatClock_t::m_flPausedTime");

extern DACCombatClock_t* g_pDACCombatClock;  // src: client.dll:0x115a7e8
extern float g_flDACCombatTimeOffset;        // src: client.dll:0x115a914 used without a clock; negative = no fight
extern float g_flDACCombatStartTime;         // src: client.dll:0x115a918

float GetActiveTimerOffset(); // src: client.dll:0x69b8a0, the same function out of line; called by 0x67c340

// guess: name
inline float ReadDACCombatTime() {
    DACCombatClock_t* pClock = g_pDACCombatClock;
    if (pClock) {
        float flTime = pClock->m_flPausedTime;
        if (flTime < 0.0f)
            flTime = ReadClientCurTime() - pClock->m_flStartTime;
        return flTime + pClock->m_flTimeOffset;
    }
    if (g_flDACCombatTimeOffset < 0.0f)
        return 0.0f;
    return (ReadClientCurTime() - g_flDACCombatStartTime) + g_flDACCombatTimeOffset;
}

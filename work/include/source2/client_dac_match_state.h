#pragma once
// The argument of the DACMatchStateChanged handlers: the match state before and after the change.
// src: client.dll:0x177b00 compares the three ints at +0x0 with 1 / 0 and the first of them with the one at +0xc;
//      client.dll:0x1d9440 reads the ints at +0x4 and +0x10. guess: every name.
#include <stdint.h>

struct DACMatchState_t {
    int32_t m_nRound;      // +0x0
    int32_t m_eRoundPhase; // +0x4
    int32_t m_ePhaseStep;  // +0x8
};

struct DACMatchStateChange_t {
    DACMatchState_t m_Old; // +0x00
    DACMatchState_t m_New; // +0x0c
};
static_assert(sizeof(DACMatchStateChange_t) == 0x18, "DACMatchStateChange_t size");

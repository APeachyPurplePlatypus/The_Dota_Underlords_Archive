#pragma once
// The client's connection state object. src: accessor client.dll:0x6be050 (function-local static).
// guess: class and member names (the accessor is named as in client_dac_ui_concommands.h, whose commands print its counters)
#include <stddef.h>
#include <stdint.h>

const int k_nConnectionStateInGame = 3; // guess: name (the post-game page offers the way back to the game in this state)

class CDACClientNetStats {
public:
    uint8_t m_Opaque00[0xe8];   // +0x00..+0xe8 // RULE-EXCEPTION: filler-member, opaque counters before m_nConnectionState
    int32_t m_nConnectionState; // +0xe8
};
static_assert(offsetof(CDACClientNetStats, m_nConnectionState) == 0xe8, "CDACClientNetStats::m_nConnectionState");

extern CDACClientNetStats* GetDACClientNetStats(); // src: client.dll:0x6be050

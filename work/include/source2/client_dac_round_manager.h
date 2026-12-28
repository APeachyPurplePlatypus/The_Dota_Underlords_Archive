#pragma once
// The object behind client.dll:0x115a7f8 (the member +0xc28 of the client simulation, 0x67296d). guess: every name.
// src: 0x6828b0 (its +0x08 is the client simulation), 0x67fc10 (+0x10 a player slot, +0x378 set when that player's state changes)
#include <stddef.h>
#include <stdint.h>

class CAnimStateRoundManager {
public:
    bool IsNoticePhaseActive(); // src: client.dll:0x6828b0

    void* m_pVtable;                 // +0x000
    class CDACClientSimulation* m_pSimulation; // +0x008
    uint8_t m_Opaque10[0x368];       // +0x010..+0x378 // RULE-EXCEPTION: filler-member, not read by the recorded functions
    bool m_bPlayerStateChanged;      // +0x378
    bool m_bCanManipulateAllUnits;   // +0x379 units may be moved in every phase (0x6828db) and on other boards (0x15d2a9)
};
static_assert(offsetof(CAnimStateRoundManager, m_bCanManipulateAllUnits) == 0x379, "CAnimStateRoundManager::m_bCanManipulateAllUnits");

extern CAnimStateRoundManager* g_pAnimStateRoundMgr; // src: client.dll:0x115a7f8

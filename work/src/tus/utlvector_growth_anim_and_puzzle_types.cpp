// CUtlVector<T>::InsertMultipleBefore for animation sequence transition and DAC puzzle combat record element types.
// src: SequenceTransitionLayer_t: CBaseAnimatingController (server.dll:0x6ff530 -> 0x6ff6a6 -> 0x71f7d0 -> m_SequenceTransitioner
//      0x949be0; client.dll:0x60e3a0).
//      DACPuzzleCombatRecord_t: CDAC_GM_Puzzle::m_vecCombatRecords (server.dll:0x22ca4e -> 0x22ff50; companion dtor
//      server.dll:0x1fd120 DACPuzzleCombatRecord_t::~DACPuzzleCombatRecord_t).
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

// guess: struct and member names; layout and ctor values (-1, 0.0f, 0.0f, 3) proven by server.dll:0x71f7d0 and 0x6ff649.
struct SequenceTransitionLayer_t {
    SequenceTransitionLayer_t()
        : m_nSequence(-1)
        , m_flCycle(0.0f)
        , m_flWeight(0.0f)
        , m_nFlags(3) {
    }

    int32_t m_nSequence; // +0x00
    float m_flCycle;     // +0x04
    float m_flWeight;    // +0x08
    int32_t m_nFlags;    // +0x0c
};
static_assert(sizeof(SequenceTransitionLayer_t) == 0x10, "SequenceTransitionLayer_t size");

// guess: struct and member names; 12-byte damage entry (align 4) copied via movsd (8 B) + mov dword (4 B) at
// server.dll:0x22cb86..0x22cb9e (vector growth server.dll:0x2300e0).
struct DACPuzzleDamageEntry_t {
    int32_t m_nUnitID;     // +0x00
    int32_t m_nAbilityID;  // +0x04
    int32_t m_nDamage;     // +0x08
};
static_assert(sizeof(DACPuzzleDamageEntry_t) == 0x0c, "DACPuzzleDamageEntry_t size");

// guess: struct and member names; 0x80 B element of CDAC_GM_Puzzle::m_vecCombatRecords
// (operator= server.dll:0x22ca30, dtor server.dll:0x1fd120, ctor loop 0x230080).
struct DACPuzzleCombatRecord_t {
    DACPuzzleCombatRecord_t()
        : m_bValid(false) {
    }

    bool m_bValid;                                      // +0x00 (byte copy 0x22cad8)
    int32_t m_nCombatResult;                            // +0x04 (dword copy 0x22cae9)
    float m_flDuration;                                 // +0x08 (dword copy 0x22caf8)
    int32_t m_nVictoryLevel;                            // +0x0c (dword copy 0x22cb01)
    int32_t m_nCombatRound;                             // +0x10 (dword copy 0x22cb0a)
    int32_t m_nCombatSeed;                              // +0x14 (dword copy 0x22cb13)
    CUtlVector<void*> m_vecHomeUnits;                   // +0x18 (0x22df80)
    CUtlVector<void*> m_vecAwayUnits;                   // +0x30 (0x22df80)
    int32_t m_nHomeScore;                               // +0x48 (dword copy 0x22cb35)
    int32_t m_nAwayScore;                               // +0x4c (dword copy 0x22cb47)
    CUtlVector<DACPuzzleDamageEntry_t> m_vecHomeDamage; // +0x50 (0x2300e0, 12-byte elements)
    CUtlVector<DACPuzzleDamageEntry_t> m_vecAwayDamage; // +0x68 (0x2300e0, 12-byte elements)
};
static_assert(offsetof(DACPuzzleCombatRecord_t, m_nCombatRound) == 0x10, "DACPuzzleCombatRecord_t::m_nCombatRound");
static_assert(offsetof(DACPuzzleCombatRecord_t, m_nCombatSeed) == 0x14, "DACPuzzleCombatRecord_t::m_nCombatSeed");
static_assert(offsetof(DACPuzzleCombatRecord_t, m_nHomeScore) == 0x48, "DACPuzzleCombatRecord_t::m_nHomeScore");
static_assert(offsetof(DACPuzzleCombatRecord_t, m_nAwayScore) == 0x4c, "DACPuzzleCombatRecord_t::m_nAwayScore");
static_assert(offsetof(DACPuzzleCombatRecord_t, m_vecHomeDamage) == 0x50, "DACPuzzleCombatRecord_t::m_vecHomeDamage");
static_assert(offsetof(DACPuzzleCombatRecord_t, m_vecAwayDamage) == 0x68, "DACPuzzleCombatRecord_t::m_vecAwayDamage");
static_assert(sizeof(DACPuzzleCombatRecord_t) == 0x80, "DACPuzzleCombatRecord_t size");

// src: server.dll:0x71f7d0 (512 B, 6 chunks), client.dll:0x60e3a0 (512 B, 6 chunks)
template int CUtlVector<SequenceTransitionLayer_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x22ff50 (399 B, 7 chunks)
template int CUtlVector<DACPuzzleCombatRecord_t>::InsertMultipleBefore(int, int);

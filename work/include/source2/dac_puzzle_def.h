#pragma once
// src: host.dll:0x1da500..0x1da6ad (DACPuzzleDef::operator=, 429 B, 5 CHAININFO chunks)
// Reconstructed Source 2 header: dac_puzzle_def.h (reads frozen tier1/kv3.h, tier1/utlvector.h, and real dac_gamemessages.pb.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"
#include "source2/tier1/utlvector.h"
#include "dac_gamemessages.pb.h"

static_assert(sizeof(CMsgGameModeState_Puzzle_ActiveRule) == 56, "CMsgGameModeState_Puzzle_ActiveRule size");

namespace DACPuzzleDetail {

struct OutOfLineVectorAssign {
    int m_Size;             // +0x00
    void* m_pMemory;        // +0x08
    int m_nAllocationCount; // +0x10
    int m_nGrowSize;        // +0x14

    OutOfLineVectorAssign& operator=(const OutOfLineVectorAssign& other); // src: host.dll:0x1bc5c0
};
static_assert(sizeof(OutOfLineVectorAssign) == 0x18, "OutOfLineVectorAssign size");

struct ActiveRuleVector {
    int m_Size;                                     // +0x00
    CMsgGameModeState_Puzzle_ActiveRule* m_pMemory; // +0x08
    int m_nAllocationCount;                         // +0x10
    int m_nGrowSize;                                // +0x14

    int InsertMultipleBefore(int elem, int num); // src: host.dll:0x1e39e0

    void RemoveMultipleFromTail(int num) {
        for (int i = m_Size - num; i < m_Size; ++i) {
            Destruct(&m_pMemory[i]);
        }
        m_Size -= num;
    }

    void SetCount(int count) {
        int delta = count - m_Size;
        if (delta > 0) {
            InsertMultipleBefore(m_Size, delta);
        } else if (delta < 0) {
            RemoveMultipleFromTail(-delta);
        }
    }

    ActiveRuleVector& operator=(const ActiveRuleVector& other) {
        if (&other != this) {
            int n = other.m_Size;
            SetCount(n);
            for (int i = 0; i < n; ++i) {
                m_pMemory[i] = other.m_pMemory[i];
            }
        }
        return *this;
    }
};
static_assert(sizeof(ActiveRuleVector) == 0x18, "ActiveRuleVector size");

struct PuzzleRewardPair {
    uint64_t m_First;  // +0x00
    uint64_t m_Second; // +0x08

    PuzzleRewardPair& operator=(const PuzzleRewardPair& other) {
        m_First = other.m_First;
        m_Second = other.m_Second;
        return *this;
    }
};
static_assert(sizeof(PuzzleRewardPair) == 0x10, "PuzzleRewardPair size");

struct RewardPairVector {
    int m_Size;                  // +0x00
    PuzzleRewardPair* m_pMemory; // +0x08
    int m_nAllocationCount;      // +0x10
    int m_nGrowSize;             // +0x14

    int InsertMultipleBefore(int elem, int num); // src: host.dll:0x1e3be0

    void SetCount(int count) {
        int delta = count - m_Size;
        if (delta > 0) {
            InsertMultipleBefore(m_Size, delta);
        } else if (delta < 0) {
            m_Size = count;
        }
    }

    RewardPairVector& operator=(const RewardPairVector& other) {
        if (&other != this) {
            int n = other.m_Size;
            SetCount(n);
            for (int i = 0; i < n; ++i) {
                m_pMemory[i] = other.m_pMemory[i];
            }
        }
        return *this;
    }
};
static_assert(sizeof(RewardPairVector) == 0x18, "RewardPairVector size");

} // namespace DACPuzzleDetail

struct DACPuzzleDef {
    virtual ~DACPuzzleDef();                                 // +0x00
    int m_nPuzzleID;                                         // +0x08
    // src: client.dll:0x1e0770 reads the KV3 member "difficulty" from +0x10 and formats +0x18 into
    //      "#dac_challenge_puzzle_%s_title". guess: names (as in DACItemDef, dac_definitions.h)
    KeyValues3* m_pKVData;                                   // +0x10
    const char* m_pszName;                                   // +0x18
    uint64_t m_nUnlockCondition;                             // +0x20
    CUtlStringKV3 m_strName;                                 // +0x28
    DACPuzzleDetail::OutOfLineVectorAssign m_vecPlayerUnits; // +0x30
    DACPuzzleDetail::ActiveRuleVector m_vecActiveRules;      // +0x48
    DACPuzzleDetail::OutOfLineVectorAssign m_vecEnemyUnits;  // +0x60
    DACPuzzleDetail::OutOfLineVectorAssign m_vecBenchUnits;  // +0x78
    DACPuzzleDetail::OutOfLineVectorAssign m_vecItems;       // +0x90
    DACPuzzleDetail::RewardPairVector m_vecRewards;          // +0xA8
    DACPuzzleDetail::OutOfLineVectorAssign m_vecModifiers;   // +0xC0

    DACPuzzleDef& operator=(const DACPuzzleDef& other); // src: host.dll:0x1da500 (429 B, 5 chunks)
};
static_assert(offsetof(DACPuzzleDef, m_strName) == 0x28, "DACPuzzleDef::m_strName offset");
static_assert(offsetof(DACPuzzleDef, m_vecActiveRules) == 0x48, "DACPuzzleDef::m_vecActiveRules offset");
static_assert(offsetof(DACPuzzleDef, m_vecRewards) == 0xA8, "DACPuzzleDef::m_vecRewards offset");
static_assert(sizeof(DACPuzzleDef) == 0xD8, "DACPuzzleDef size");

#pragma once
// src: host.dll:0x1da500..0x1da6ad (DACPuzzleDef::operator=, 429 B, 5 CHAININFO chunks)
// Reconstructed Source 2 header: dac_puzzle_def.h (reads frozen tier1/kv3.h, tier1/utlvector.h, and real dac_gamemessages.pb.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/dac_definitions.h"
#include "source2/tier1/kv3.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/tier1_utlvector_nested.h"
#include "dac_gamemessages.pb.h"

static_assert(sizeof(CMsgGameModeState_Puzzle_ActiveRule) == 56, "CMsgGameModeState_Puzzle_ActiveRule size");

// src: host.dll:0x1bb360 (CUtlVector<DACPuzzleSetup*>::PurgeAndDeleteElements, 343 B, exact-refs),
//      host.dll:0x1bb0c0 (CUtlVectorKV3<DACSetupActionEntry>::~CUtlVectorKV3).
struct DACPuzzleSetup {
    CUtlVector<void*> m_vecItems;                    // +0x00
    CUtlVector<void*> m_vecUnits;                    // +0x18
    CUtlVectorKV3<DACSetupActionEntry> m_vecActions; // +0x30 (dtor host.dll:0x1bb0c0)
};
static_assert(sizeof(DACPuzzleSetup) == 0x48, "DACPuzzleSetup size");

namespace DACPuzzleDetail {

struct OutOfLineVectorAssign : public CUtlVector<void*> {
    OutOfLineVectorAssign& operator=(const OutOfLineVectorAssign& other); // src: host.dll:0x1bc5c0
};
static_assert(sizeof(OutOfLineVectorAssign) == 0x18, "OutOfLineVectorAssign size");

struct OutOfLineSetupAutoPurgeAssign : public CUtlVectorAutoPurge<DACPuzzleSetup*> {
    OutOfLineSetupAutoPurgeAssign& operator=(const OutOfLineSetupAutoPurgeAssign& other); // src: host.dll:0x1bc5c0
};
static_assert(sizeof(OutOfLineSetupAutoPurgeAssign) == 0x18, "OutOfLineSetupAutoPurgeAssign size");

struct ActiveRuleVector : public CUtlVector<CMsgGameModeState_Puzzle_ActiveRule> {
    int InsertMultipleBefore(int elem, int num); // src: host.dll:0x1e39e0

    void RemoveMultipleFromTail(int num) {
        for (int i = m_Size - num; i < m_Size; ++i) {
            Destruct(&m_Memory.Base()[i]);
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
                m_Memory.Base()[i] = other.m_Memory.Base()[i];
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

struct RewardPairVector : public CUtlVector<PuzzleRewardPair> {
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
                m_Memory.Base()[i] = other.m_Memory.Base()[i];
            }
        }
        return *this;
    }
};
static_assert(sizeof(RewardPairVector) == 0x18, "RewardPairVector size");

} // namespace DACPuzzleDetail

// src: RTTI .?AUDACPuzzleDef@@ : IDACGameDefinition (host.dll:0x1dfa70 dtor, 0x1da500 operator=)
struct DACPuzzleDef : public IDACGameDefinition {
    int m_nPuzzleID;                                                 // +0x08
    // src: client.dll:0x1e0770 reads the KV3 member "difficulty" from +0x10 and formats +0x18 into
    //      "#dac_challenge_puzzle_%s_title". guess: names (as in DACItemDef, dac_definitions.h)
    KeyValues3* m_pKVData;                                           // +0x10
    const char* m_pszName;                                           // +0x18
    uint64_t m_nUnlockCondition;                                     // +0x20
    CUtlStringKV3 m_strName;                                         // +0x28
    DACPuzzleDetail::OutOfLineVectorAssign m_vecPlayerUnits;         // +0x30
    DACPuzzleDetail::ActiveRuleVector m_vecActiveRules;              // +0x48
    DACPuzzleDetail::OutOfLineVectorAssign m_vecAvailableAlliances;  // +0x60 str "m_vecAvailableAlliances.IsEmpty()"
    DACPuzzleDetail::OutOfLineVectorAssign m_vecAvailableUnits;      // +0x78 str "m_vecAvailableUnits.IsEmpty()"
    DACPuzzleDetail::OutOfLineSetupAutoPurgeAssign m_vecSetups;      // +0x90
    DACPuzzleDetail::RewardPairVector m_vecRewards;                  // +0xA8
    DACPuzzleDetail::OutOfLineVectorAssign m_vecModifiers;           // +0xC0

    DACPuzzleDef& operator=(const DACPuzzleDef& other); // src: host.dll:0x1da500 (429 B, 5 chunks)
    void ParseModelOverrides();                         // src: host.dll:0x1b48d0 (797 B, 3 chunks); guess: name
    void ParseAndBindAvailableContent();                // src: host.dll:0x1b4bf0 (740 B, 3 chunks); str "DACPuzzleDef::ParseAndBindAvailableContent"
    void ParseAndBindSetup();                           // src: host.dll:0x1b5a60 (757 B, 3 chunks); guess: name
    void RebindReferences() {                           // guess: name (inlined in host.dll:0x1c39c0)
        ParseAndBindAvailableContent();
        ParseAndBindSetup();
        ParseModelOverrides();
    }
};
static_assert(offsetof(DACPuzzleDef, m_strName) == 0x28, "DACPuzzleDef::m_strName offset");
static_assert(offsetof(DACPuzzleDef, m_vecActiveRules) == 0x48, "DACPuzzleDef::m_vecActiveRules offset");
static_assert(offsetof(DACPuzzleDef, m_vecRewards) == 0xA8, "DACPuzzleDef::m_vecRewards offset");
static_assert(sizeof(DACPuzzleDef) == 0xD8, "DACPuzzleDef size");

// KV3 table member name + value pair passed by value to ParseAvailableFromOperations; guess: name
struct KV3MemberPair_t {
    CKV3MemberName m_Name;
    KeyValues3* m_pVal;

    KV3MemberPair_t(const CKV3MemberName& name, KeyValues3* pVal)
        : m_Name(name.m_nHash, name.m_pszName), m_pVal(pVal) {}
};
static_assert(sizeof(KV3MemberPair_t) == 0x18, "KV3MemberPair_t size");

DACPuzzleSetup* ParseSetupAddOwnedItems(KeyValues3* pKV);          // src: host.dll:0x1b4ee0; guess: name
DACPuzzleSetup* ParseSetupAddOwnedUnits(KeyValues3* pKV);          // src: host.dll:0x1b53c0; guess: name
DACPuzzleSetup* ParseSetupAddModifiers(KeyValues3* pKV);           // src: host.dll:0x1b5920; guess: name
CUtlVector<void*> ParseAvailableAlliances(KV3MemberPair_t member); // src: host.dll:0x1bb4c0; guess: name
CUtlVector<void*> ParseAvailableUnits(KV3MemberPair_t member);     // src: host.dll:0x1bba40; guess: name

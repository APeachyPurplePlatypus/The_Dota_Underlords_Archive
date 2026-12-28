#pragma once
// The conditions of the event challenges. One static function per condition key of the challenge definitions;
// server.dll:0x3183e0 registers all of them by name hash and server.dll:0x31afb0 looks them up.
// src: keys (string arguments of server.dll:0x3183e0): "cost", "round_type", "game_mode" ...; field offsets from
//      0x31afb0 (tree walk), 0x318040 (fills the event) and the functions themselves; parse error text "Failed to parse
//      internal condition in challenge %s" (server.dll:0x190330).
// guess: all type, member and function names

#include "../../../include/source2/dac_definitions.h"
#include "../../../include/source2/dac_game_manager.h"
#include "../../../include/source2/dac_unit_state.h"
#include "../../../include/source2/server_dac_gamerules_w20.h"

// Values from the jump tables, e.g. server.dll:0x319260
enum EChallengeOperator : int {
    k_EChallengeOperator_Greater = 0,
    k_EChallengeOperator_Less = 1,
    k_EChallengeOperator_GreaterOrEqual = 2,
    k_EChallengeOperator_LessOrEqual = 3,
    k_EChallengeOperator_Equal = 4,
    k_EChallengeOperator_NotEqual = 5,
};

// Values from the tree walk server.dll:0x31afb0
enum EChallengeConditionType : int {
    k_EChallengeConditionType_And = 0,
    k_EChallengeConditionType_Or = 1,
    k_EChallengeConditionType_Child = 2,
    k_EChallengeConditionType_Compare = 3,
};

struct ChallengeCondition_t {
    uint32_t m_unKeyHash;              // +0x00
    CUtlString m_strValue;             // +0x08
    int32_t m_nValue;                  // +0x10
    float m_flValue;                   // +0x14 not read by these functions
    bool m_bValue;                     // +0x18
    EChallengeConditionType m_eType;   // +0x1c
    EChallengeOperator m_eOperator;    // +0x20
};
static_assert(offsetof(ChallengeCondition_t, m_nValue) == 0x10, "ChallengeCondition_t::m_nValue");
static_assert(offsetof(ChallengeCondition_t, m_eOperator) == 0x20, "ChallengeCondition_t::m_eOperator");

struct ChallengeEvent_t {
    CDACPlayerState* m_pPlayer;           // +0x00
    CDACPlayerState* m_pSourcePlayer;     // +0x08 not read by these functions
    CDACUnitState* m_pUnitState;          // +0x10
    CDACUnitState* m_pSourceUnitState;    // +0x18
    const DACUnitDef* m_pUnitDef;         // +0x20 0x319f90 and 0x31a400 read its keywords when the event has no unit
    CDAC_NPC* m_pUnit;                    // +0x28
    CDAC_NPC* m_pSourceUnit;              // +0x30
    const DACItemDef* m_pItemDef;         // +0x38
    int32_t m_nValue;                     // +0x40
    int32_t m_nUnk44;                     // +0x44 not read by these functions
    bool m_bMirrorTeams;                  // +0x48
    CUtlString m_strConcept;              // +0x50
};
static_assert(offsetof(ChallengeEvent_t, m_pUnit) == 0x28, "ChallengeEvent_t::m_pUnit");
static_assert(offsetof(ChallengeEvent_t, m_bMirrorTeams) == 0x48, "ChallengeEvent_t::m_bMirrorTeams");

struct ChallengeConditionMap_t; // server.dll:0x1275850, the registry; handed to every function and not used by them

template <class T>
inline bool CompareChallengeValue(EChallengeOperator eOperator, T value, T expected)
{
    switch (eOperator) {
    case k_EChallengeOperator_Equal:
        return value == expected;
    case k_EChallengeOperator_Greater:
        return value > expected;
    case k_EChallengeOperator_GreaterOrEqual:
        return value >= expected;
    case k_EChallengeOperator_Less:
        return value < expected;
    case k_EChallengeOperator_LessOrEqual:
        return value <= expected;
    case k_EChallengeOperator_NotEqual:
        return value != expected;
    }
    return false;
}

// For values that can only be equal or different
template <class T>
inline bool CompareChallengeIdentity(T value, T expected, EChallengeOperator eOperator)
{
    if (eOperator != k_EChallengeOperator_Equal && eOperator != k_EChallengeOperator_NotEqual)
        return false;
    return (value == expected) == (eOperator == k_EChallengeOperator_Equal);
}

// The usual case: a number of the event against the number of the condition
inline bool CompareWithCondition(const ChallengeCondition_t* pCondition, int nValue)
{
    int nExpected = pCondition->m_nValue;
    return CompareChallengeValue(pCondition->m_eOperator, nValue, nExpected);
}

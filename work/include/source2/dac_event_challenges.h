#pragma once
// Challenge slots, challenge lists and criteria sets of the DAC event definitions (KeyValues3 event files).
// src: disasm and strings of the event loader server.dll:0x193b90..0x1a00b0 ("Failed to parse criteria set!", "Challenge
//      specifier references challenge %s, ..."). EventChallengeDef_t, EventChallengeList_t and EventChallengeSlot_t are
//      the names in the element-size strings of the CUtlMap nodes (server.dll:0x2030a0, 0x203300, 0x203560); the other
//      type names and all member names are guesses.

#include <stddef.h>
#include <stdint.h>

#include "dac_event_ids.h"
#include "econ_item_tools.h"
#include "tier1/kv3.h"
#include "tier1/utlstring.h"
#include "tier1/utlsymbol.h"
#include "tier1/utlvector.h"

// "type" of a criteria block, server.dll:0x1a00b0 (guess: names of the enum and of its values)
enum EEventCriteriaType : uint32_t {
    k_eEventCriteria_CurrencyCost = 1,
};

struct EventCriteria_t {
    EEventCriteriaType m_eType;     // +0x00
    uint32_t m_nTarget;            // +0x04
    CUtlVector<uint32_t> m_vecValues; // +0x08 one value per level
};
static_assert(sizeof(EventCriteria_t) == 0x20, "EventCriteria_t size");

struct EventCriteriaSet_t {
    CUtlVector<uint32_t> m_vecMustComplete;      // +0x00 per level: how many of the criteria and child sets are needed
    CUtlVector<EventCriteria_t> m_vecCriteria;   // +0x18
    CUtlVector<EventCriteriaSet_t> m_vecChildSets; // +0x30

    uint32_t RequiredValue(EEventCriteriaType type, uint32_t target) const;
};
static_assert(sizeof(EventCriteriaSet_t) == 0x48, "EventCriteriaSet_t size");

struct EventNoDupeList_t; // name from the CUtlMap node string, server.dll:0x2037c0

// The parts of a reward block; keys in the comments are read by server.dll:0x19cd30.
struct EventCurrencyGrant_t { // "currency_grants"
    uint8_t m_nCurrency = 0;
    uint32_t m_nAmount = 0;
};
struct EventChallengeGrant_t { // "challenge_grants"
    uint16_t m_nSlot = 0;
    bool m_bActivate = false;
    uint32_t m_nProgress = 0;
};
struct EventClaimProgress_t { // "claim_progress_no_reward"
    uint16_t m_nClaim = 0;
    uint32_t m_nProgress = 0;
};
struct EventItemGrant_t { // "grant_item"; starts at zero (server.dll:0xc6c08)
    uint32_t m_nItemDef = 0;
};

// Name from the element-size string of the CUtlMap node, server.dll:0x203f70.
struct EventClaimRewards_t {
    EventClaimRewards_t& operator=(const EventClaimRewards_t& other); // src: server.dll:0x19eb50 (memberwise)

    CUtlVector<EventCurrencyGrant_t> m_vecCurrencyGrants;   // +0x00
    uint32_t m_nPlaceholderItemDef = 0;                     // +0x18 "placeholder_item"; starts at zero (server.dll:0x197af3)
    CUtlVector<EventItemGrant_t> m_vecGrantItems;           // +0x20
    CUtlVector<item_definition_index_t> m_vecItems38;       // +0x38 searched by client.dll:0x695380; guess: meaning not known
    CUtlVector<EventItemGrant_t> m_vecItems50;              // +0x50 guess: meaning not known
    CUtlVector<EventNoDupeList_t*> m_vecNoDupeLists;        // +0x68 "no_dupe_list"
    CUtlVector<EventNoDupeList_t*> m_vecResetNoDupeLists;   // +0x80 "reset_no_dupe_lists"
    CUtlVector<EventChallengeGrant_t> m_vecChallengeGrants; // +0x98
    CUtlVector<EventClaimProgress_t> m_vecClaimProgress;    // +0xb0
};
static_assert(sizeof(EventClaimRewards_t) == 0xc8, "EventClaimRewards_t size");

// One entry of EventNoDupeList_t; server.dll:0x195fb0 looks for an entry with the same id before it appends a new one.
// guess: name and member names
struct EventNoDupeListEntry_t {
    CUtlVector<uint16_t> m_vecRollNumbers; // +0x00 "roll_numbers", at most 1000
    uint16_t m_unRewardID = 0;             // +0x18 "reward_id", at most 0x7fff
    EventClaimRewards_t m_rewards;         // +0x20
};
static_assert(sizeof(EventNoDupeListEntry_t) == 0xe8, "EventNoDupeListEntry_t size");

// A list of rewards that are given at most once. src: the constructor server.dll:0x195b30 and 0x195780, which sets name and id;
// guess: all member names.
struct EventNoDupeList_t {
    CUtlString m_sName;                  // +0x000 "name"
    CUtlVector<EventNoDupeListEntry_t> m_vecEntries; // +0x008 appended to by server.dll:0x1961dc
    EventNoDupeListID_t m_nID;           // +0x020 "id", at most 0x7fff
    EventClaimRewards_t m_rewards;       // +0x028
    uint32_t m_nField0f0 = 0;            // +0x0f0 meaning not known
    EventClaimRewards_t m_lastRewards;   // +0x0f8
    bool m_bField1c0 = false;            // +0x1c0 meaning not known
};
static_assert(sizeof(EventNoDupeList_t) == 0x1c8, "EventNoDupeList_t size");

// One block of "claims". src: the loader server.dll:0x19bf80 (keys in the comments) and 0x19c500; guess: name
struct EventClaim_t {
    EventClaimID_t m_nClaimID;      // +0x00 "id"
    CUtlString m_sName;             // +0x08 "name"
    uint32_t m_unMaxClaims = 0;     // +0x10 "max_claims", 1 to 100
    bool m_bClientAutoClaim = false; // +0x14 "client_auto_claim"
    bool m_bDisabled = false;       // +0x15 "disabled"
    CUtlVector<CUtlSymbol> m_vecTags; // +0x18 "tags"
    EventCriteriaSet_t m_criteria;  // +0x30 "criteria" or "criteria_set", one level per claim
    EventClaimRewards_t m_rewards;       // +0x78 "rewards"
};
static_assert(sizeof(EventClaim_t) == 0x140, "EventClaim_t size");

struct EventChallengeGoal_t {
    // goals are sorted with the default comparison (server.dll:0x19113e passes a zeroed std::less)
    bool operator<(const EventChallengeGoal_t& other) const { return m_nRequiredProgress < other.m_nRequiredProgress; }

    uint32_t m_nRequiredProgress = 0; // +0x00 "goal"; starts at zero (server.dll:0x1f9020)
    EventClaimRewards_t m_rewards;     // +0x08 "reward"
};
static_assert(sizeof(EventChallengeGoal_t) == 0xd0, "EventChallengeGoal_t size");

// "config" (server.dll:0x197230)
struct DACChallengeConfig_t {
    uint16_t m_nChallengeID;                     // +0x00
    uint32_t m_nUnk04;                           // +0x04 guess: meaning not known
    uint8_t m_nConfig;                           // +0x08
    CUtlVector<EventChallengeGoal_t> m_vecGoals; // +0x10 sorted by the required progress; one level per goal
    uint8_t m_Opaque28[0x8e];                    // RULE-EXCEPTION: filler-member, members not reconstructed yet
    bool m_bDisabled;                            // +0xb6
};
static_assert(offsetof(DACChallengeConfig_t, m_bDisabled) == 0xb6, "DACChallengeConfig_t::m_bDisabled offset");
static_assert(offsetof(DACChallengeConfig_t, m_vecGoals) == 0x10, "DACChallengeConfig_t::m_vecGoals offset");

struct EventChallengeDef_t {
    uint16_t m_nChallengeID;                         // +0x00
    CUtlVector<DACChallengeConfig_t*> m_vecConfigs; // +0x08
    uint32_t m_nUnk20;                               // +0x20 guess: meaning not known
    bool m_bDisabled;                                // +0x24
    CUtlString m_sName;                              // +0x28 src: server.dll:0x195420 (Set), 0x1f2195 (Purge)
};
static_assert(offsetof(EventChallengeDef_t, m_bDisabled) == 0x24, "EventChallengeDef_t::m_bDisabled offset");
static_assert(offsetof(EventChallengeDef_t, m_sName) == 0x28, "EventChallengeDef_t::m_sName offset");
static_assert(sizeof(EventChallengeDef_t) == 0x30, "EventChallengeDef_t size");

struct EventChallengeList_t;

// Exactly one of: a list of challenges, a challenge, a configuration of a challenge (server.dll:0x197230).
struct EventChallengeSpecifier_t {
    uint32_t GetMinLevels() const; // src: server.dll:0x193b90 (parked)

    const EventChallengeList_t* m_pList;     // +0x00
    const EventChallengeDef_t* m_pChallenge; // +0x08
    const DACChallengeConfig_t* m_pConfig; // +0x10
};
static_assert(sizeof(EventChallengeSpecifier_t) == 0x18, "EventChallengeSpecifier_t size");

struct EventChallengeListEntry_t {
    EventChallengeSpecifier_t m_specifier; // +0x00
    uint32_t m_nWeight;                    // +0x18 guess: only the 0x20 stride is known
};
static_assert(sizeof(EventChallengeListEntry_t) == 0x20, "EventChallengeListEntry_t size");

struct EventChallengeList_t {
    CUtlVector<EventChallengeListEntry_t> m_vecEntries; // +0x00
    uint32_t m_nTotalWeight = 0;                        // +0x18 guess: name; zero in a new list, server.dll:0x197020
};
static_assert(sizeof(EventChallengeList_t) == 0x20, "EventChallengeList_t size");

class CDACEventDefinition;

struct EventChallengeSlot_t {
    ~EventChallengeSlot_t(); // src: server.dll:0x198f30 (memberwise)

    bool ParseBody(KeyValues3* pKV, const CDACEventDefinition* pEvent, CUtlString* pError); // src: server.dll:0x193280, guess: name

    // guess: name. src: client.dll:0x11086d reads the tag through the constructed argument, as for a parameter by value
    bool HasTag(CUtlSymbol tag) const { return m_vecTags.HasElement(tag); }

    CUtlString m_sName;                          // +0x00
    CUtlVector<CUtlSymbol> m_vecTags;            // +0x08 "tags"
    CUtlString m_sUnk20;                         // +0x20 guess: meaning not known
    EventChallengeSpecifier_t m_initialChallenge; // +0x28
    uint16_t m_nSlotID;                          // +0x40
    EventCriteriaSet_t m_criteria48;             // +0x48 guess: meaning not known
    EventCriteriaSet_t m_criteria90;             // +0x90 guess: meaning not known
    uint32_t m_nUnkD8;                           // +0xd8
    bool m_bUnkDC;                               // +0xdc starts true
    uint32_t m_nUnkE0;                           // +0xe0
    CUtlVector<EventChallengeGoal_t> m_vecGoals; // +0xe8
    bool m_bUnk100;                              // +0x100
};
static_assert(sizeof(EventChallengeSlot_t) == 0x108, "EventChallengeSlot_t size");

#pragma once
// The definition of one event of the DAC item schema (challenge lists, configurations). guess: class and member names;
// the loader server.dll:0x197230 reports "Challenge specifier references challenge %s with config %u but no
// configuration ..." when FindChallengeConfig returns null, and 0x197c90 / 0x196760 use the other two lookups.
// src: server.dll:0x1a0cd0, 0x1a0e00, 0x1a0f20

#include <stddef.h>
#include <stdint.h>

#include "dac_event_ids.h"
#include "dac_shareddefs.h"
#include "tier1/utldict.h"
#include "tier1/utlhashmaplarge.h"
#include "tier1/utlmap.h"
#include "tier1/utlsymbol.h"
#include "tier1/utlvector.h"

class CUtlString;
class item_definition_index_t; // econ_item_tools.h
struct CKV3MemberName;
struct EventChallengeDef_t;
struct EventChallengeList_t;
struct EventChallengeSlot_t;
struct EventChallengeSpecifier_t;
struct EventClaim_t;
struct EventCriteria_t;
struct EventCriteriaSet_t;
struct EventNoDupeList_t;
struct EventClaimRewards_t;
struct KeyValues3;
struct DACChallengeConfig_t;
struct EventCurrency_t; // guess: name; the "currencies" blocks, searched by name in server.dll:0x19f15c

// One "match_rewards" block. src: the loader server.dll:0x19ed90 (keys in the comments); guess: names of the types
struct EventMatchRewardCurrency_t {
    uint8_t m_nCurrency; // +0x00 "currency"
    uint32_t m_unAmount; // +0x04 "amount"
};
struct EventMatchRewardChallenge_t {
    uint8_t m_Opaque0[8]; // RULE-EXCEPTION: filler-member, "challenge", "config_id" and "amount"; order not known
};
struct EventMatchReward_t {
    uint32_t m_nMatchMode;                                 // +0x00 "match_mode": 0 all, 1 casual, 4 ranked
    uint32_t m_nGameMode;                                  // +0x04 "game_mode": 0 all, 1 normal, 2 turbo, 3 duos
    uint8_t m_nMinPlace;                                   // +0x08 "min_place"
    uint8_t m_nMaxPlace;                                   // +0x09 "max_place"
    CUtlVector<EventMatchRewardCurrency_t> m_vecCurrencies; // +0x10 "currencies"
    CUtlVector<EventMatchRewardChallenge_t> m_vecChallenges; // +0x28 "challenges"
};
static_assert(sizeof(EventMatchReward_t) == 0x40, "EventMatchReward_t size");

class IDACEventProgress; // guess: name; what a player has reached in an event (base of CDACEventProgressMsg, client.dll:0xd1d678)

// src: server.dll:0x1930d0 (reads KV3 string array of tags into CUtlVector<CUtlSymbol>)
void ParseKV3Tags(CUtlVector<CUtlSymbol>* pOutTags, KeyValues3* pKV);

// One item an underlord gets once the criteria are met. guess: names; src: client.dll:0x6968e0
struct EventUnlockItem_t;

// src: compared inline, not through a function pointer: client.dll:0x110527 (SetSelectedUnderlord) and 0xe2b69
struct UnderlordIDLess {
    bool operator()(UnderlordID_t a, UnderlordID_t b) const { return a.m_Value < b.m_Value; }
};

class CDACEventDefinition {
public:
    DACChallengeConfig_t* FindChallengeConfig(uint16_t nChallenge, uint8_t nConfig) const;
    EventChallengeSlot_t* FindChallengeSlot(EventChallengeSlotID_t nSlot) const; // server.dll:0x1a0e00
    EventCurrency_t* FindCurrency(EventCurrencyID_t nCurrency) const; // server.dll:0x1a0f20
    // The rewards for a match that ended in this place. src: server.dll:0x1a13f0
    CUtlVector<EventMatchReward_t*> FindMatchRewards(uint32_t nMatchMode, uint32_t nGameMode, int nPlace) const;
    // The item definitions of the talents an underlord can pick at this level. src: server.dll:0x1a1580
    void GetUnderlordTalents(UnderlordID_t nUnderlord, uint32_t nLevel, CUtlVector<item_definition_index_t>* pTalents) const;
    int GetTalentLevel(item_definition_index_t nTalentItemDef) const; // -1 when no underlord has it. src: server.dll:0x1a17b0

    EventID_t GetEventID() const { return m_nEventID; } // guess: name; src: expanded in client.dll:0x10fabd

    // Queries of the client. guess: names
    CUtlVector<EventClaim_t*> FindClaimsWithItem(item_definition_index_t nItemDef) const;       // src: client.dll:0x695380
    CUtlVector<EventChallengeSlot_t*> FindChallengeSlotsWithTag(const char* pszTag) const;      // src: client.dll:0x695a60
    CUtlVector<EventChallengeSlot_t*> FindChallengeSlotsWithTags(const CUtlVector<CUtlSymbol>& tags) const; // src: client.dll:0x695c20 (parked)
    bool IsCriterionMet(const EventCriteria_t& criterion, uint32_t nLevel, IDACEventProgress* pProgress) const; // src: client.dll:0x695ef0
    bool AreCriteriaMet(const EventCriteriaSet_t& criteria, uint32_t nLevel, IDACEventProgress* pProgress) const; // src: client.dll:0x695e00
    item_definition_index_t FindUnlockedItem(IDACEventProgress* pProgress, uint32_t nOwner, uint16_t nSlot) const; // src: client.dll:0x6968e0
    bool CanClaim(EventClaimID_t nClaimID, uint32_t nTimesClaimed, IDACEventProgress* pProgress) const; // src: client.dll:0x696a80 (parked)
    void GetUnderlords(CUtlVector<UnderlordID_t>* pUnderlords) const;                           // src: client.dll:0x697e40
    bool HasUnderlord(UnderlordID_t nUnderlord) const { // src: expanded in client.dll:0x1104fb
        return m_mapUnderlords.Find(nUnderlord) != m_mapUnderlords.InvalidIndex();
    }

    // The KeyValues3 loader; every function appends a line per error to pError. guess: names
    bool CreateChallengeLists(KeyValues3* pKV, CUtlString* pError); // an empty list for every name. src: server.dll:0x197020, client.dll:0x68b690
    bool ParseChallengeSpecifier(KeyValues3* pKV, EventChallengeSpecifier_t* pSpecifier, CUtlString* pError); // src: server.dll:0x197230
    bool ParseCriteria(KeyValues3* pKV, uint32_t nLevels, EventCriteriaSet_t* pSet, CUtlString* pError);      // src: server.dll:0x1a00b0
    bool ParseCriteriaSet(KeyValues3* pKV, uint32_t nLevels, EventCriteriaSet_t* pSet, CUtlString* pError);   // src: server.dll:0x19fe40
    bool ParseCriteriaOrSet(KeyValues3* pKV, const CKV3MemberName& criteriaName, const CKV3MemberName& setName, uint32_t nLevels,
                            bool bOptional, EventCriteriaSet_t* pSet, CUtlString* pError); // src: server.dll:0x19f6f0
    bool ParseChallengeSlots(KeyValues3* pKV, CUtlString* pError);                         // src: server.dll:0x1990a0
    bool ParseClaims(KeyValues3* pKV, CUtlString* pError);                                 // src: server.dll:0x19bf80
    bool ParseClaimRewards(KeyValues3* pKV, CUtlString* pError);                           // src: server.dll:0x19c500
    EventClaim_t* FindClaim(EventClaimID_t nClaimID);                                      // src: inlined in server.dll:0x19bf80
    EventClaim_t* FindClaimByName(const char* pszName);                                    // src: inlined in server.dll:0x19bf80
    bool ParseRewardTemplates(KeyValues3* pKV, CUtlString* pError);                        // src: server.dll:0x1979a0
    bool CreateNoDupeLists(KeyValues3* pKV, CUtlString* pError);                           // src: server.dll:0x195780
    // pVariables: the values "$name" stands for, or null
    bool ParseRewards(KeyValues3* pKV, EventClaimRewards_t* pRewards, KeyValues3* pVariables, CUtlString* pError); // src: server.dll:0x19cd30

private:
    EventID_t m_nEventID;   // +0x000 src: client.dll:0x10fabd, the key of the player's event info
    uint32_t m_Opaque004;   // RULE-EXCEPTION: filler-member, meaning not known
    uint32_t m_unStartTime; // +0x008 RTime32, 0 when the event never starts
    uint32_t m_Opaque00c;   // RULE-EXCEPTION: filler-member, meaning not known
    uint32_t m_unEndTime;   // +0x010 RTime32, 0 when the event does not end
    CUtlMap<EventClaimID_t, EventClaim_t, int, CDefLess<EventClaimID_t>> m_mapClaims; // +0x018 "claims"
    uint8_t m_Opaque048[0x60]; // RULE-EXCEPTION: filler-member, members not reconstructed yet
    CUtlHashMapLarge<uint32_t, DACChallengeConfig_t*> m_mapChallengeConfigs; // +0x0a8 key: challenge << 16 | config
    CUtlHashMapLarge<EventChallengeSlotID_t, EventChallengeSlot_t*> m_mapChallengeSlots; // +0x100
    CUtlDict<const EventChallengeDef_t*> m_dictChallenges;      // +0x158
    CUtlDict<EventChallengeList_t*> m_dictChallengeLists;       // +0x188
    CUtlDict<const EventChallengeSlot_t*> m_dictChallengeSlots; // +0x1b8
    CUtlMap<EventNoDupeListID_t, const EventNoDupeList_t*, int, CDefLess<EventNoDupeListID_t>> m_mapNoDupeLists; // +0x1e8
    CUtlDict<EventNoDupeList_t*> m_dictNoDupeLists;             // +0x218
    CUtlHashMapLarge<EventCurrencyID_t, EventCurrency_t*> m_mapCurrencies;    // +0x248
    uint8_t m_Opaque2a0[0x18]; // RULE-EXCEPTION: filler-member, members not reconstructed yet
    CUtlVector<EventMatchReward_t*> m_vecMatchRewards;                        // +0x2b8 "match_rewards"
    CUtlHashMapLarge<uint32_t, CUtlVector<item_definition_index_t>> m_mapUnderlordTalents;   // +0x2d0 key: underlord << 16 | level
    CUtlMap<UnderlordID_t, bool, int, UnderlordIDLess> m_mapUnderlords;       // +0x328 "underlords": id, "enabled"
    uint8_t m_Opaque358[0x50]; // RULE-EXCEPTION: filler-member, members not reconstructed yet
    CUtlDict<EventClaimRewards_t*> m_dictRewardTemplates;                     // +0x3a8 rewards that other blocks refer to by name
    CUtlMap<uint32_t, CUtlVector<EventUnlockItem_t*>, int, CDefLess<uint32_t>> m_mapUnlockItems; // +0x3d8 key: owner << 16 | slot
};

// guess: name. The tree of the loaded events has a one-byte comparator (client.dll:0x21c9be copies it uninitialized).
struct EventIDLess_t {
    EventIDLess_t(int = 0) {}
    bool operator()(const EventID_t& lhs, const EventID_t& rhs) const { return lhs.m_nValue < rhs.m_nValue; }
    bool operator!() const { return false; }
};

// The loaded events by id. guess: names; src: client.dll:0x1199540, used by client.dll:0x6985b0 and 0x10c150
class CDACEventDefinitions {
public:
    CDACEventDefinitions() : m_pField00(nullptr) {} // src: expanded in client.dll:0x21c9af

    CUtlVector<EventID_t> GetEventIDs() const; // src: client.dll:0x6985b0

    EventID_t GetCurrentEventID() const { return m_nCurrentEvent; } // guess: name; src: expanded in client.dll:0x64d339

    bool HasEvents() const { return m_mapEvents.Count() > 0; } // guess: name; src: expanded in client.dll:0x10faa5

    // src: expanded in client.dll:0x21ca13
    CDACEventDefinition* GetCurrentEvent() const {
        const int i = m_mapEvents.FindKey(GetCurrentEventID());
        return i != m_mapEvents.InvalidIndex() ? m_mapEvents[i] : nullptr;
    }

private:
    void* m_pField00;           // +0x00 meaning not known
    EventID_t m_nCurrentEvent;  // +0x08
    CUtlMap<EventID_t, CDACEventDefinition*, int, EventIDLess_t> m_mapEvents; // +0x10
};

// src: function-local static client.dll:0x1199540 (guard 0x1199530, atexit destructor 0xc773f0)
inline CDACEventDefinitions& EventDefinitions() {
    static CDACEventDefinitions s_Definitions;
    return s_Definitions;
}

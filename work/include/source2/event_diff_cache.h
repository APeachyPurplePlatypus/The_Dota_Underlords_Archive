#pragma once
// EventDiffCache_t: the last known state of one event, compared with the new one to send the change events.
// src: stored map names CUtlMap<class EventClaimID_t,struct EventDiffCache_t::Claim_t,int,...> (client.dll NewNode 0x127800) and
//      CUtlMap<class EventCurrencyID_t,struct EventDiffCache_t::Currency_t,int,...> (0x127ce0); one per event, 0x109180.
// guess: member names
#include <stdint.h>

#include "dac_event_ids.h"
#include "tier1/utlmap.h"
#include "tier1/utlvector.h"

class CDACEventDefinition;
class CMsgGCToClientEventInfo;

struct EventDiffCache_t {
    struct Claim_t { // read as one 16-bit value at node +0x12, client.dll:0x1086dc
        uint16_t m_unState;
    };
    struct Currency_t { // 4 bytes: the node has 0x18 bytes, client.dll:0x127da6
        uint32_t m_unAmount;
    };
    // src: client.dll:0x1087d0 reads and compares the fields (node +0x14, 0x18 bytes): the first six come from the player's challenge
    // (+0x20, +0x30, +0x24, +0x34, +0x28, +0x2c), the last one is "tiers reached > tiers seen"
    struct Challenge_t {
        uint16_t m_unTemplateID;
        uint8_t m_unUnk02;
        int32_t m_nUnk04;
        uint8_t m_unUnk08;
        uint32_t m_unTiersSeen;
        uint32_t m_unProgress;
        bool m_bHasNewTier;
    };

    // The four parts of an update; expanded together in client.dll:0x109180. guess: names of all five
    void Update(EventID_t unEventID, const CMsgGCToClientEventInfo& info, bool bNotify);
    void UpdateClaims(const CDACEventDefinition* pDefinition, const CMsgGCToClientEventInfo& info, bool bNotify);     // client.dll:0x1083b0
    void UpdateChallenges(const CDACEventDefinition* pDefinition, const CMsgGCToClientEventInfo& info, bool bNotify); // client.dll:0x1087d0
    void UpdateRewards(const CDACEventDefinition* pDefinition, const CMsgGCToClientEventInfo& info, bool bNotify);    // client.dll:0x107dd0
    void UpdateCurrencies(const CDACEventDefinition* pDefinition, const CMsgGCToClientEventInfo& info, bool bNotify); // client.dll:0x108d50

    // src: the constructor is expanded in client.dll:0x109180 (operator new of 0xa8 bytes)
    CUtlMap<EventClaimID_t, Claim_t, int, CDefLess<EventClaimID_t>> m_mapClaims;                         // +0x00
    CUtlMap<EventChallengeSlotID_t, Challenge_t, int, CDefLess<EventChallengeSlotID_t>> m_mapChallenges; // +0x30
    CUtlVector<uint32_t> m_vecRewards;                                                                   // +0x60
    CUtlMap<EventCurrencyID_t, Currency_t, int, CDefLess<EventCurrencyID_t>> m_mapCurrencies;            // +0x78
};
static_assert(sizeof(EventDiffCache_t) == 0xa8, "EventDiffCache_t size");
static_assert(sizeof(EventDiffCache_t::Challenge_t) == 0x18, "EventDiffCache_t::Challenge_t size");
static_assert(sizeof(EventDiffCache_t::Claim_t) == 2, "EventDiffCache_t::Claim_t size");
static_assert(sizeof(EventDiffCache_t::Currency_t) == 4, "EventDiffCache_t::Currency_t size");

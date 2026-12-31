#pragma once
// src: str "CDACEventSchema::Initialize" @ client.dll:0xe3d058,
//      str "C:\buildworker\dac_rel_win64\build\src\game\shared\dac\dac_event_schema.cpp" @ 0xe3d080,
//      str "Failed to initialize event schema.  %s" @ 0xe3cb20
// CDACEventSchema (game/shared/dac/dac_event_schema.h): one 0x140-byte schema per event, built by the
// static CDACEventSchema::Initialize (client.dll:0x10c150) for event 0 and every listed event; the
// schema of the current event becomes the active one. Callers reach it through the inline accessor
// below, which runs Initialize the first time.

#include "../../../include/source2/tier1/utlhashmaplarge.h"
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/client_panorama_uievent_factories_ext.h" // EventID_t, EventCurrencyID_t
#include "../../../include/source2/tier1/utlmap.h"

class UnderlordID_t; // src: RTTI .?AVUnderlordID_t@@ (defined in client_panorama_uievent_factories_ext.h)

class CMsgGCToClientEventInfo_Currency;
class CDACEventDefinition;

extern uint32_t g_unLocalAccountID; // src: client.dll:0x10c9e2b

// src: the 16-bit stores of client.dll:0x10eeab. guess: name
class EventChallengeID_t {
public:
    EventChallengeID_t() : m_nValue(0) {}
    constexpr EventChallengeID_t(uint16_t nValue) : m_nValue(nValue) {}
    bool operator==(const EventChallengeID_t& other) const { return other.m_nValue == m_nValue; }
    uint16_t m_nValue;
};

struct EventIDLess {
    bool operator()(const EventID_t& a, const EventID_t& b) const { return a.m_nValue < b.m_nValue; }
};

#ifdef PROTOBUF_dac_5fgcmessages_5fclient_2eproto__INCLUDED // for the sources that include dac_gcmessages_client.pb.h first
// The event infos the game coordinator sent, by account and event. guess: names; src: client.dll:0x10a8978 (map)
struct DACEventInfoKey_t {
    uint32_t m_unAccountID;
    EventID_t m_unEventID;

    DACEventInfoKey_t() {}
    DACEventInfoKey_t(uint32_t unAccountID, EventID_t unEventID) : m_unAccountID(unAccountID), m_unEventID(unEventID) {}
};
struct DACEventInfoKeyLess_t {
    // src: expanded in client.dll:0x1108df, 0x10ed1f, 0x110d7f and 0x10faef
    bool operator()(const DACEventInfoKey_t& a, const DACEventInfoKey_t& b) const {
        if (a.m_unAccountID != b.m_unAccountID)
            return a.m_unAccountID < b.m_unAccountID;
        return a.m_unEventID.m_nValue < b.m_unEventID.m_nValue;
    }
};
struct DACEventInfoEntry_t {
    CMsgGCToClientEventInfo* m_pInfo; // +0x00
};
#endif

class CDACEventSchema {
public:
    explicit CDACEventSchema(EventID_t nEventId); // src: client.dll:0x10c7a0 (stores the id at +0x00)

    static void Initialize(); // src: client.dll:0x10c150

    // guess: names. s_pDefaultSchema (client.dll:0x1131b20) holds the event-0 schema and doubles as the
    // "initialized" flag; s_pActiveSchema (client.dll:0x1131b28) starts as the same pointer and is
    // replaced by the schema whose id matches the current event.
    static CDACEventSchema* s_pDefaultSchema;
    static CDACEventSchema* s_pActiveSchema;

    static CDACEventSchema* GetActiveSchema() {
        if (!s_pDefaultSchema) {
            Initialize();
        }
        return s_pActiveSchema;
    }

    // guess: names. The schemas by event id, filled by Initialize; an unknown event gets the default schema.
    static CUtlMap<EventID_t, CDACEventSchema*, int, EventIDLess> s_mapSchemas; // src: client.dll:0x10a8a30

    static CDACEventSchema* GetSchema(EventID_t nEventID) {
        if (!s_pDefaultSchema) {
            Initialize();
        }
        int nIndex = s_mapSchemas.Find(nEventID);
        return nIndex != s_mapSchemas.InvalidIndex() ? s_mapSchemas[nIndex] : s_pDefaultSchema;
    }

    // guess: name, from the "HasEventData" panel class its result drives (client.dll:0x1573c0, 0x15d040).
    bool HasEventData() const; // src: client.dll:0x10f9f0

    // guess: name, from the "cfg/selected_underlord.lst" file it writes.
    void SetSelectedUnderlord(UnderlordID_t unUnderlord); // src: client.dll:0x1104f0

    // guess: name, from the "cfg/selected_underlord.lst" file it reads.
    void LoadSelectedUnderlord(); // src: client.dll:0x10cb60

    // guess: names, from the "cfg/active_challenge_slot_id.lst" file they read and write. Set checks the slot first:
    // without the tag "ObjectiveSlot" or without a challenge of the local player no slot is active.
    void LoadActiveChallengeSlot();                              // src: client.dll:0x10cd40
    void SetActiveChallengeSlot(EventChallengeSlotID_t nSlot);   // src: client.dll:0x110800
    void StoreActiveChallengeSlot(EventChallengeSlotID_t nSlot); // src: client.dll:0x1109a0

    // src: guess - looks up the player's currency, falling back to an empty message.
    const CMsgGCToClientEventInfo_Currency& GetCurrency(EventCurrencyID_t id) const; // client.dll:0x110c40

    UnderlordID_t GetSelectedUnderlord() const; // src: guess - validate the selection against the event definition

#ifdef PROTOBUF_dac_5fgcmessages_5fclient_2eproto__INCLUDED
    static CUtlMap<DACEventInfoKey_t, DACEventInfoEntry_t*, int, DACEventInfoKeyLess_t> s_mapEventInfos; // src: client.dll:0x10a8978

    // guess: name. What the coordinator sent about an event for the local player, null before that
    static const CMsgGCToClientEventInfo* FindLocalPlayerEventInfo(EventID_t unEventID) {
        int nIndex = s_mapEventInfos.Find(DACEventInfoKey_t(g_unLocalAccountID, unEventID));
        if (nIndex != s_mapEventInfos.InvalidIndex() && s_mapEventInfos[nIndex])
            return s_mapEventInfos[nIndex]->m_pInfo;
        return nullptr;
    }

    // guess: name. What the coordinator sent for the local player, else the empty info of the schema.
    const CMsgGCToClientEventInfo* GetLocalPlayerEventInfo() const {
        const CMsgGCToClientEventInfo* pInfo = FindLocalPlayerEventInfo(m_unEventID);
        return pInfo ? pInfo : &m_DefaultEventInfo;
    }

    // guess: name. The challenge the local player has in this slot, 0 for none. src: expanded in client.dll:0x1108b1
    EventChallengeID_t GetChallengeInSlot(EventChallengeSlotID_t nSlot) const {
        if (const CMsgGCToClientEventInfo* pInfo = GetLocalPlayerEventInfo()) {
            for (int i = 0; i < pInfo->challenges_size(); ++i) {
                const CMsgGCToClientEventInfo_Challenge& challenge = pInfo->challenges(i);
                if (challenge.slot_id() == nSlot.m_nValue)
                    return EventChallengeID_t(challenge.challenge_id());
            }
        }
        return EventChallengeID_t();
    }
#endif

    // src: constructor client.dll:0x10c7a0
    EventID_t m_unEventID;          // +0x00 the constructor's argument
    CDACEventDefinition* m_pDefinition; // +0x08 guess: currency definition lookup at 0x13d3b4
    EventCurrencyID_t m_nLevelCurrencyID; // +0x10 guess: currency for playerStateLevel at 0x13d397
    uint32_t m_nMaxLevel;           // +0x14 level at the maximum event point balance
    EventCurrencyID_t m_nCityKeyCurrencyID; // +0x18 "city_key"
    EventCurrencyID_t m_nCurrencyID; // +0x19 guess: name (the world map page compares it with the updated currency, 0xa8dd7)
    UnderlordID_t m_nSelectedUnderlord; // +0x1a guess: initialized at 0x10c7c3, validated at 0xe2b69
#ifdef PROTOBUF_dac_5fgcmessages_5fclient_2eproto__INCLUDED
    CMsgGCToClientEventInfo m_DefaultEventInfo; // +0x20 src: constructor client.dll:0x10c7cb; guess: name
#else
    uint64_t m_aDefaultEventInfo[24]; // +0x20 CMsgGCToClientEventInfo
#endif
    EventChallengeSlotID_t m_nActiveChallengeSlot; // +0xe0 guess: name, from the file "cfg/active_challenge_slot_id.lst"
    CUtlHashMapLarge<int, int> m_mapEventData; // +0xe8 guess: key and value types unknown
};
static_assert(sizeof(CDACEventSchema) == 0x140, "event schema size");
static_assert(offsetof(CDACEventSchema, m_nActiveChallengeSlot) == 0xe0, "active challenge slot");
static_assert(offsetof(CDACEventSchema, m_mapEventData) == 0xe8, "event data");
static_assert(offsetof(CDACEventSchema, m_nSelectedUnderlord) == 0x1a, "selected underlord");
static_assert(offsetof(CDACEventSchema, m_nCurrencyID) == 0x19, "CDACEventSchema::m_nCurrencyID");
static_assert(offsetof(CDACEventSchema, m_nActiveChallengeSlot) == 0xe0, "active challenge slot");

#pragma once
// src: str "CDACEventSchema::Initialize" @ client.dll:0xe3d058,
//      str "C:\buildworker\dac_rel_win64\build\src\game\shared\dac\dac_event_schema.cpp" @ 0xe3d080,
//      str "Failed to initialize event schema.  %s" @ 0xe3cb20
// CDACEventSchema (game/shared/dac/dac_event_schema.h): one 0x140-byte schema per event, built by the
// static CDACEventSchema::Initialize (client.dll:0x10c150) for event 0 and every listed event; the
// schema of the current event becomes the active one. Callers reach it through the inline accessor
// below, which runs Initialize the first time.

#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/client_panorama_uievent_factories_ext.h" // EventID_t, EventCurrencyID_t
#include "../../../include/source2/tier1/utlmap.h"

class UnderlordID_t; // src: RTTI .?AVUnderlordID_t@@ (defined in client_panorama_uievent_factories_ext.h)

class CMsgGCToClientEventInfo_Currency;
class CDACEventDefinition;

extern uint32_t g_unLocalAccountID; // src: client.dll:0x10c9e2b

struct EventIDLess {
    bool operator()(const EventID_t& a, const EventID_t& b) const { return a.m_nValue < b.m_nValue; }
};

class CDACEventSchema {
public:
    explicit CDACEventSchema(uint16_t nEventId); // src: client.dll:0x10c7a0 (stores the id at +0x00)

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

    // src: guess - looks up the player's currency, falling back to an empty message.
    const CMsgGCToClientEventInfo_Currency& GetCurrency(EventCurrencyID_t id) const; // client.dll:0x110c40

    UnderlordID_t GetSelectedUnderlord() const; // src: guess - validate the selection against the event definition

    // Leading members, from the constructor's stores; the rest of the 0x140 bytes is not declared.
    EventID_t m_unEventID;          // +0x00 the constructor's argument
    CDACEventDefinition* m_pDefinition; // +0x08 guess: currency definition lookup at 0x13d3b4
    EventCurrencyID_t m_nLevelCurrencyID; // +0x10 guess: currency for playerStateLevel at 0x13d397
    int32_t m_nUnk14;               // +0x14 constructor 0
    uint8_t m_nUnk18;               // +0x18 constructor 0 (one 16-bit store with the next one)
    EventCurrencyID_t m_nCurrencyID; // +0x19 guess: name (the world map page compares it with the updated currency, 0xa8dd7)
    UnderlordID_t m_nSelectedUnderlord; // +0x1a guess: initialized at 0x10c7c3, validated at 0xe2b69
};
static_assert(offsetof(CDACEventSchema, m_nSelectedUnderlord) == 0x1a, "selected underlord");
static_assert(offsetof(CDACEventSchema, m_nCurrencyID) == 0x19, "CDACEventSchema::m_nCurrencyID");

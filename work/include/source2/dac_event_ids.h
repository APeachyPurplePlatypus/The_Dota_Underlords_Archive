#pragma once
// Strong id classes of the DAC event definitions. src: RTTI of the panorama events that carry them
// (.?AV?$CUIEvent1@VEventChallengeSlotID_t@@@panorama@@, .?AVEventCurrencyID_t@@, .?AVEventID_t@@); moved here unchanged
// from client_panorama_uievent_factories_ext.h, which includes this file.
// guess: the operand order of operator==, as in PlayerSlot_t (dac_player_slot.h); evidence: the hash map searches of
// server.dll:0x1990a0 compare the stored id on the left (`cmp [r8+rdx*8],r10w`).

#include <stdint.h>

class EventID_t {
public:
    EventID_t() : m_nValue(0) {}
    explicit EventID_t(uint16_t nValue) : m_nValue(nValue) {}
    bool operator==(const EventID_t& other) const { return other.m_nValue == m_nValue; }
    bool operator<(const EventID_t& other) const { return m_nValue < other.m_nValue; }
    uint16_t m_nValue;
};
static_assert(sizeof(EventID_t) == 2, "EventID_t size");

// src: RTTI .?AVEventCurrencyID_t@@ (second argument type of DACEventCurrencyUpdated, type descriptor client.dll:0x10ce8b0);
//      one byte: compared as r8b at client.dll:0xa8dd7
class EventCurrencyID_t {
public:
    EventCurrencyID_t() : m_nValue(0) {}
    constexpr EventCurrencyID_t(uint8_t nValue) : m_nValue(nValue) {}
    bool operator==(const EventCurrencyID_t& other) const { return other.m_nValue == m_nValue; }
    uint8_t m_nValue;
};
static_assert(sizeof(EventCurrencyID_t) == 1, "EventCurrencyID_t size");

class EventChallengeSlotID_t {
public:
    EventChallengeSlotID_t() : m_nValue(0) {}
    constexpr EventChallengeSlotID_t(uint16_t nValue) : m_nValue(nValue) {}
    bool operator==(const EventChallengeSlotID_t& other) const { return other.m_nValue == m_nValue; }
    uint16_t m_nValue;
};
static_assert(sizeof(EventChallengeSlotID_t) == 2, "EventChallengeSlotID_t size");

// src: RTTI .?AVEventClaimID_t@@ (client.dll)
class EventClaimID_t {
public:
    EventClaimID_t() : m_nValue(0) {}
    constexpr EventClaimID_t(uint16_t nValue) : m_nValue(nValue) {}
    bool operator<(const EventClaimID_t& other) const { return m_nValue < other.m_nValue; }
    uint16_t m_nValue;
};
static_assert(sizeof(EventClaimID_t) == 2, "EventClaimID_t size");

// Name from the element-size string of the CUtlMap node, server.dll:0x1fea20.
class EventNoDupeListID_t {
public:
    EventNoDupeListID_t() : m_nValue(0) {}
    constexpr EventNoDupeListID_t(uint16_t nValue) : m_nValue(nValue) {}
    bool operator<(const EventNoDupeListID_t& other) const { return m_nValue < other.m_nValue; }
    uint16_t m_nValue;
};
static_assert(sizeof(EventNoDupeListID_t) == 2, "EventNoDupeListID_t size");

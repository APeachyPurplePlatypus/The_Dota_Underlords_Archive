#pragma once
// src: disasm (client.dll:0x884440, 0xa38470, 0xa38310, 0x77c8a0)
// Client CUtlVector::AddToTail append helpers (timeline events and CUtlString-bearing named records)
// (reads frozen tier1_containers.h and tier1/utlvector.h 100% read-only; 0 filler arrays, 0 unrolled spacers, 0 manual vtable fields, 0 shadow containers, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1_containers.h"

struct ClientTimelineEvent72_t {
    void* m_pSource;
    void* m_pTarget;
    uint64_t m_nKeyA;
    uint64_t m_nKeyB;
    uint64_t m_nKeyC;
    uint64_t m_nKeyD;
    uint64_t m_nFlags;
    float m_flStartTime;
    float m_flEndTime;
    uint32_t m_nState;

    ClientTimelineEvent72_t()
        : m_pSource(nullptr),
          m_pTarget(nullptr),
          m_nKeyA(0),
          m_nKeyB(0),
          m_nKeyC(0),
          m_nKeyD(0),
          m_nFlags(0),
          m_flStartTime(-1.0f),
          m_flEndTime(-1.0f),
          m_nState(0) {}
};
static_assert(offsetof(ClientTimelineEvent72_t, m_flStartTime) == 0x38,
              "ClientTimelineEvent72_t::m_flStartTime offset");
static_assert(offsetof(ClientTimelineEvent72_t, m_nState) == 0x40,
              "ClientTimelineEvent72_t::m_nState offset");
static_assert(sizeof(ClientTimelineEvent72_t) == 0x48, "ClientTimelineEvent72_t size");

class CClientTimelineEventVector : public CUtlVector<ClientTimelineEvent72_t> {
public:
    ClientTimelineEvent72_t* AppendEvent(); // src: client.dll:0x884440 (ch=5, 283 B)
};

struct CClientAssignableUtlString : public CUtlString {
    CClientAssignableUtlString() : CUtlString() {}
    CClientAssignableUtlString(const CClientAssignableUtlString& other) : CUtlString() {
        Set(other.Get());
    }
    CClientAssignableUtlString& operator=(const CClientAssignableUtlString& other); // src: client.dll:0xbf6490
};
static_assert(sizeof(CClientAssignableUtlString) == sizeof(CUtlString),
              "CClientAssignableUtlString size");

struct ClientNamedItem24_t {
    CClientAssignableUtlString m_Name;
    uint32_t m_nValue;
    uint64_t m_nData;

    ClientNamedItem24_t(const ClientNamedItem24_t& other) : m_Name() {
        m_Name = other.m_Name;
        m_nValue = other.m_nValue;
        m_nData = other.m_nData;
    }
};
static_assert(offsetof(ClientNamedItem24_t, m_nValue) == 0x08,
              "ClientNamedItem24_t::m_nValue offset");
static_assert(offsetof(ClientNamedItem24_t, m_nData) == 0x10,
              "ClientNamedItem24_t::m_nData offset");
static_assert(sizeof(ClientNamedItem24_t) == 0x18, "ClientNamedItem24_t size");

struct ClientNamedBitfieldItem24_t {
    CClientAssignableUtlString m_Name;
    uint32_t m_nValue;
    uint8_t m_bFlagA : 1;
    uint8_t m_bFlagB : 1;
    uint8_t m_bFlagC : 1;
    uint8_t m_bFlagD : 1;
    uint64_t m_nData;

    ClientNamedBitfieldItem24_t(const ClientNamedBitfieldItem24_t& other)
        : m_Name(), m_nValue(0), m_nData(0) {
        m_Name = other.m_Name;
        m_nValue = other.m_nValue;
        m_nData = other.m_nData;
        m_bFlagA = other.m_bFlagA;
        m_bFlagB = other.m_bFlagB;
        m_bFlagC = other.m_bFlagC;
        m_bFlagD = other.m_bFlagD;
    }
};
static_assert(offsetof(ClientNamedBitfieldItem24_t, m_nValue) == 0x08,
              "ClientNamedBitfieldItem24_t::m_nValue offset");
static_assert(offsetof(ClientNamedBitfieldItem24_t, m_nData) == 0x10,
              "ClientNamedBitfieldItem24_t::m_nData offset");
static_assert(sizeof(ClientNamedBitfieldItem24_t) == 0x18, "ClientNamedBitfieldItem24_t size");

struct ClientPtrPair16_t {
    void* m_pFirst;
    void* m_pSecond;

    ClientPtrPair16_t() : m_pFirst(nullptr), m_pSecond(nullptr) {}
    ClientPtrPair16_t(const ClientPtrPair16_t& other) : m_pFirst(nullptr), m_pSecond(nullptr) {
        m_pSecond = other.m_pSecond;
        m_pFirst = other.m_pFirst;
    }
};
static_assert(sizeof(ClientPtrPair16_t) == 0x10, "ClientPtrPair16_t size");

struct ClientNamedRecord64_t {
    CClientAssignableUtlString m_Name;
    uint64_t m_nId;
    ClientPtrPair16_t m_PrimaryPair;
    ClientPtrPair16_t m_SecondaryPair;
    uint32_t m_nFlags;
    float m_flWeight;
    uint32_t m_nPriority;
};
static_assert(offsetof(ClientNamedRecord64_t, m_nFlags) == 0x30,
              "ClientNamedRecord64_t::m_nFlags offset");
static_assert(sizeof(ClientNamedRecord64_t) == 0x40, "ClientNamedRecord64_t size");

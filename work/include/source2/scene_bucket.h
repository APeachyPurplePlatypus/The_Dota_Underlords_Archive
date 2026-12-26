#pragma once
#include <cstddef>
#include <cstdint>
#include "source2/tier1/utlvector.h"

// src: guess - tracked entry reached from the wearable's scene node.
// client.dll 0x6318b0 tests the flags and signed bucket before registration.
struct CTrackedEntry {
    uint8_t m_Opaque00[0x4c]; // RULE-EXCEPTION: filler-member, unresolved prefix before flags read at 0x631961
    uint8_t m_nFlags;
    int16_t m_nLODFlags;
    int32_t m_nGeneration;
    int32_t m_nIndex : 24;
    int32_t m_nBucket : 8;
};
static_assert(offsetof(CTrackedEntry, m_nLODFlags) == 0x4e, "bucket layout");
static_assert(offsetof(CTrackedEntry, m_nGeneration) == 0x50, "bucket layout");
static_assert(sizeof(CTrackedEntry) == 0x58, "bucket layout");

// src: guess - double-buffered registration lists at client.dll 0x1150720.
// 0x2c3c10..0x2c3d29 rotates four buckets, incrementing each counter.
struct CBucketTable {
    CUtlVector<CTrackedEntry*> m_vecLists[4][2];
    uint8_t m_OpaqueC0[0x50]; // RULE-EXCEPTION: filler-member, unresolved region preceding generation counters at +0x110
    int32_t m_nGenerations[4];

    void Register(CTrackedEntry* pEntry);
};
static_assert(offsetof(CBucketTable, m_nGenerations) == 0x110, "bucket layout");
extern CBucketTable g_BucketTable;

#pragma once
// src: RTTI (.?AVCDirtySpatialPartitionEntityList@@, .?AVIGameSystem@@ in server.dll & client.dll);
//      disasm server.dll:0x802690 & client.dll:0x8311f0 (96 B x2 = 192 B).
// Canonical Source 2 CDirtySpatialPartitionEntityList header (reads frozen entity_common.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "entity_common.h"

struct SpatialPartitionSetInner_t {
    ~SpatialPartitionSetInner_t();
    uint8_t m_OpaqueSet[0x40]; // +0x00..+0x40 // RULE-EXCEPTION: filler-member, opaque spatial partition entity set (+0x00..+0x40)
};
static_assert(sizeof(SpatialPartitionSetInner_t) == 0x40, "SpatialPartitionSetInner_t size");

struct SpatialPartitionSet_t {
    SpatialPartitionSetInner_t m_Inner;
    void ClearAll();
    ~SpatialPartitionSet_t() { ClearAll(); }
};
static_assert(sizeof(SpatialPartitionSet_t) == 0x40, "SpatialPartitionSet_t size");

class CDirtySpatialPartitionEntityList : public IGameSystem {
public:
    uint8_t m_OpaqueBase[0x10];   // +0x10..+0x20 // RULE-EXCEPTION: filler-member, opaque CBaseGameSystem prefix (+0x10..+0x20)
    SpatialPartitionSet_t m_List; // +0x20..+0x60

    CDirtySpatialPartitionEntityList();
    ~CDirtySpatialPartitionEntityList() override {} // src: server.dll:0x802690, client.dll:0x8311f0
};
static_assert(offsetof(CDirtySpatialPartitionEntityList, m_List) == 0x20, "m_List offset");
static_assert(sizeof(CDirtySpatialPartitionEntityList) == 0x60, "CDirtySpatialPartitionEntityList size");

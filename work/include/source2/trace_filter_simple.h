#pragma once
// src: RTTI .?AVCTraceFilter@@, .?AVCTraceFilterSimple@@ (server.dll, client.dll); CTraceFilter layout from its
//      constructor server.dll:0x782590, the pass entity from server.dll:0x3c6ec0.
// trace_filter_skip_two.h and server_trace_filter_against_entity_list.h carry older forms of these classes for recorded
// rows: do not include them together with this header.

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_common.h"

class CBaseEntity;

class CTraceFilter {
public:
    virtual ~CTraceFilter();
    virtual bool ShouldHitEntity(CBaseEntity* pEntity) = 0; // slot 1

    uint64_t m_nInteractsWith;       // +0x08 (0x83001 from the constructor)
    uint64_t m_nInteractsExclude;    // +0x10
    uint64_t m_nInteractsAs;         // +0x18
    CEntityHandle m_hEntityToIgnore; // +0x20 guess: name
    uint16_t m_nHierarchyIdToIgnore; // +0x24 guess: name
    uint8_t m_nCollisionGroup;       // +0x26 (3 from the constructor)
    uint8_t m_nFlags;                // +0x27 guess: name
    uint32_t m_nObjectSetMask;       // +0x28 (7 from the constructor)
};
static_assert(offsetof(CTraceFilter, m_hEntityToIgnore) == 0x20, "CTraceFilter::m_hEntityToIgnore offset");
static_assert(offsetof(CTraceFilter, m_nHierarchyIdToIgnore) == 0x24, "CTraceFilter::m_nHierarchyIdToIgnore offset");
static_assert(sizeof(CTraceFilter) == 0x30, "CTraceFilter size");

// public SDK util_shared.h
typedef bool (*ShouldHitFunc_t)(CBaseEntity* pEntity, uint64_t nContentsMask);
bool PassServerEntityFilter(const CBaseEntity* pTouch, const CBaseEntity* pPass); // src: public SDK name; server.dll:0x74f840, client.dll:0x70d6b0

class CTraceFilterSimple : public CTraceFilter {
public:
    bool ShouldHitEntity(CBaseEntity* pEntity) override; // src: server.dll:0x74fd10, client.dll:0x70db80
    virtual void SetPassEntity(CBaseEntity* pPassEntity); // slot 2 (+0x10) src: Source SDK name; server.dll:0x3c6ec0, client.dll:0x08efa0 (client vtable 0xe507c8 slot 2)

    CBaseEntity* m_pPassEnt;                        // +0x30
    ShouldHitFunc_t m_pExtraShouldHitCheckFunction; // +0x38 public SDK name
};
static_assert(offsetof(CTraceFilterSimple, m_pPassEnt) == 0x30, "CTraceFilterSimple::m_pPassEnt offset");
static_assert(sizeof(CTraceFilterSimple) == 0x40, "CTraceFilterSimple size");

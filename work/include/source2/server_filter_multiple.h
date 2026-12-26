#pragma once
// src: RTTI (.?AVCBaseFilter@@, .?AVCFilterMultiple@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CBaseFilter 0x498 [3 fields], CFilterMultiple 0x520 [4 fields],
//              base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CBaseFilter / CFilterMultiple header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

struct datamap_t;
struct inputdata_t;
// ---- CBaseFilter (schema server.dll.json: sizeof 0x498, 3 fields, base CBaseEntity 0x440) ----
class CBaseFilter : public CBaseEntity {
public:
    static datamap_t m_DataMap; // src: server.dll:0x11a00a0 (the map the recorded data description of CBaseFilter fills; named by its entity class info)
    bool PassesDamageFilter(const CTakeDamageInfo& info) override; // slot 93 (+0x2e8): server.dll:0x837a30
    bool PassesFilter(CBaseEntity* pCaller, CBaseEntity* pEntity) { // public Source SDK filters.cpp
        bool baseResult = PassesFilterImpl(pCaller, pEntity);
        return m_bNegated ? !baseResult : baseResult;
    }

    void InputTestActivator(inputdata_t& inputdata); // server.dll:0x837ac0; data description server.dll:0x6c8c7 ("TestActivator"); public Source SDK filters.h

    virtual bool PassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity); // slot 210 (+0x690): server.dll:0x0951f0; public Source SDK filters.h
    virtual bool PassesDamageFilterImpl(const CTakeDamageInfo& info);          // slot 211 (+0x698): server.dll:0x837a60; public Source SDK filters.h

    bool m_bNegated;         // +0x440
    CEntityOutput m_OnPass;  // +0x448
    CEntityOutput m_OnFail;  // +0x470
};
static_assert(offsetof(CBaseFilter, m_bNegated) == 0x440, "CBaseFilter::m_bNegated");
static_assert(offsetof(CBaseFilter, m_OnPass) == 0x448, "CBaseFilter::m_OnPass");
static_assert(offsetof(CBaseFilter, m_OnFail) == 0x470, "CBaseFilter::m_OnFail");
static_assert(sizeof(CBaseFilter) == 0x498, "CBaseFilter size");

// ---- CFilterMultiple (schema server.dll.json: sizeof 0x520, 4 fields, base CBaseFilter 0x498) ----
class CFilterMultiple : public CBaseFilter {
public:
    bool PassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity) override; // server.dll:0x837e50 (323 B)
    bool PassesDamageFilterImpl(const CTakeDamageInfo& info) override;          // server.dll:0x837fa0 (276 B)

    int32_t m_nFilterType;           // +0x498
    uint32_t m_nReserved49c;         // +0x49c
    const char* m_iFilterName[10];   // +0x4a0..+0x4f0
    CBaseHandle m_hFilter[10];       // +0x4f0..+0x518
    int32_t m_nFilterCount;          // +0x518
    uint32_t m_nReserved51c;         // +0x51c
};
static_assert(offsetof(CFilterMultiple, m_nFilterType) == 0x498, "CFilterMultiple::m_nFilterType");
static_assert(offsetof(CFilterMultiple, m_iFilterName) == 0x4a0, "CFilterMultiple::m_iFilterName");
static_assert(offsetof(CFilterMultiple, m_hFilter) == 0x4f0, "CFilterMultiple::m_hFilter");
static_assert(offsetof(CFilterMultiple, m_nFilterCount) == 0x518, "CFilterMultiple::m_nFilterCount");
static_assert(sizeof(CFilterMultiple) == 0x520, "CFilterMultiple size");

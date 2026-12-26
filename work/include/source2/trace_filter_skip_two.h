#pragma once
// src: RTTI (.?AVCTraceFilterSimple@@, .?AVCTraceFilterSkipTwoEntities@@);
//      server.dll:0x74feb0 / client.dll:0x70dd20 (CTraceFilterSkipTwoEntities::ShouldHitEntity, 64 B, zero /d2).

#include <stddef.h>
#include <stdint.h>

extern bool PassServerEntityFilter(void* pTouch, void* pPass);

class CTraceFilterSimple {
public:
    virtual ~CTraceFilterSimple();
    virtual bool ShouldHitEntity(void* pEnt);

    uint8_t m_FilterHeader[0x18]; // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque trace filter header
    uint32_t m_hPassEnt;          // +0x20
    uint16_t m_nHierarchyId;      // +0x24
    uint8_t m_FilterMid[0x0a];    // +0x26..+0x30 // RULE-EXCEPTION: filler-member, opaque trace filter mid fields
    void* m_pPassEnt;             // +0x30
    uint8_t m_FilterTail[0x08];   // +0x38..+0x40 // RULE-EXCEPTION: filler-member, opaque trace filter tail
};
static_assert(offsetof(CTraceFilterSimple, m_pPassEnt) == 0x30, "CTraceFilterSimple::m_pPassEnt");
static_assert(sizeof(CTraceFilterSimple) == 0x40, "CTraceFilterSimple size");

class CTraceFilterSkipTwoEntities : public CTraceFilterSimple {
public:
    void* m_pPassEnt2; // +0x40
    virtual bool ShouldHitEntity(void* pEnt) override;
};
static_assert(offsetof(CTraceFilterSkipTwoEntities, m_pPassEnt2) == 0x40, "CTraceFilterSkipTwoEntities::m_pPassEnt2");
static_assert(sizeof(CTraceFilterSkipTwoEntities) == 0x48, "CTraceFilterSkipTwoEntities size");

#pragma once
// src: RTTI (.?AVCLogicRelay@@ in server.dll); schema (work/schemas/server.dll.json: CLogicRelay sizeof 0x498,
//      base CLogicalEntity 0x440, 7 fields). Own declaration with the outputs as CEntityIOOutput
//      (w176_entity_io.h); include/CLogicRelay.h declares them with the shared CEntityOutput.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "w176_entity_io.h"

class CLogicRelay : public CLogicalEntity {
public:
    void Think(); // vtable slot 123 (+0x3d8), server.dll:0x75c740

    CEntityIOOutput m_OnTrigger;  // +0x440
    CEntityIOOutput m_OnSpawn;    // +0x468
    bool m_bDisabled;             // +0x490
    bool m_bWaitForRefire;        // +0x491
    bool m_bTriggerOnce;          // +0x492
    bool m_bFastRetrigger;        // +0x493
    bool m_bPassthoughCaller;     // +0x494 (schema spelling)
};
static_assert(offsetof(CLogicRelay, m_OnSpawn) == 0x468, "CLogicRelay::m_OnSpawn");
static_assert(offsetof(CLogicRelay, m_bTriggerOnce) == 0x492, "CLogicRelay::m_bTriggerOnce");
static_assert(sizeof(CLogicRelay) == 0x498, "CLogicRelay size");

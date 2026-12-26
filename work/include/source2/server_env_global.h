#pragma once
// src: RTTI (.?AVCEnvGlobal@@ in server.dll); schema (work/schemas/server.dll.json: 0x480, 5 fields, base CLogicalEntity);
//      m_outCounter holds an integer: the constructor expanded in server.dll:0x889da0 stores the vtable of CEntityOutputTemplate<int>.
#include "server_entities.h"
#include "entity_io.h"

class CEnvGlobal : public CLogicalEntity {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x8821e0

    CEntityOutputTemplate<int> m_outCounter; // +0x440
    CUtlSymbolLarge m_globalstate;           // +0x468
    int32_t m_triggermode;                   // +0x470
    int32_t m_initialstate;                  // +0x474
    int32_t m_counter;                       // +0x478
};
static_assert(offsetof(CEnvGlobal, m_globalstate) == 0x468, "CEnvGlobal::m_globalstate");
static_assert(offsetof(CEnvGlobal, m_counter) == 0x478, "CEnvGlobal::m_counter");
static_assert(sizeof(CEnvGlobal) == 0x480, "CEnvGlobal size");

#pragma once
// src: RTTI .?AVCLogicRelay@@ (server.dll); schema (work/schemas/server.dll.json: CLogicRelay sizeof 0x498, 7 fields,
//      base CLogicalEntity 0x440); Source SDK 2013 game/server/logicrelay.h.
// The client module has a class of the same name (client_logic_relay.h): never include both in one translation unit.
#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "entity_io.h"

class CLogicRelay : public CLogicalEntity {
public:
    // src: str "InputCancelPending" (class data description); Source SDK 2013 game/server/logicrelay.cpp
    void Think() override;                           // slot 123, server.dll:0x75c740
    void InputCancelPending(inputdata_t& inputdata); // server.dll:0x75ca30
    void InputTrigger(inputdata_t& inputdata);       // server.dll:0x75ca90

    CEntityIOOutput m_OnTrigger; // +0x440
    CEntityIOOutput m_OnSpawn;   // +0x468
    bool m_bDisabled;            // +0x490
    bool m_bWaitForRefire;       // +0x491
    bool m_bTriggerOnce;         // +0x492
    bool m_bFastRetrigger;       // +0x493
    bool m_bPassthoughCaller;    // +0x494
};
static_assert(offsetof(CLogicRelay, m_OnSpawn) == 0x468, "CLogicRelay::m_OnSpawn");
static_assert(offsetof(CLogicRelay, m_bWaitForRefire) == 0x491, "CLogicRelay::m_bWaitForRefire");
static_assert(sizeof(CLogicRelay) == 0x498, "CLogicRelay size");

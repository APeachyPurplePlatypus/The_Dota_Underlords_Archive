#pragma once
// src: RTTI .?AVCLogicalEntity@@, .?AVCLogicRelay@@ (client.dll); schema (CLogicalEntity sizeof 0x4d8, no fields;
//      CLogicRelay sizeof 0x530, 7 fields); inline constructor in the schema class ops client.dll:0x30f820 (the two
//      outputs only).
// The server module has classes of the same names (server_entities.h): never include both sides in one translation unit.
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "entity_io.h"

struct datamap_t;
class CLogicalEntity : public C_BaseEntity {
public:
    static datamap_t m_DataMap; // src: client.dll:0x10906a8 (the map the recorded data description of CLogicalEntity fills; named by its entity class info)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
static_assert(sizeof(CLogicalEntity) == 0x4d8, "CLogicalEntity size");

class CLogicRelay : public CLogicalEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CEntityIOOutput m_OnTrigger;  // +0x04d8
    CEntityIOOutput m_OnSpawn;    // +0x0500
    bool m_bDisabled;             // +0x0528
    bool m_bWaitForRefire;        // +0x0529
    bool m_bTriggerOnce;          // +0x052a
    bool m_bFastRetrigger;        // +0x052b
    bool m_bPassthoughCaller;     // +0x052c

    // src: str "InputCancelPending" (class data description); Source SDK 2013 game/server/logicrelay.cpp
    void InputCancelPending(inputdata_t& inputdata); // client.dll:0x736fd0
    void InputTrigger(inputdata_t& inputdata);       // client.dll:0x737030, Source SDK 2013 name
};
static_assert(offsetof(CLogicRelay, m_OnSpawn) == 0x500, "CLogicRelay::m_OnSpawn");
static_assert(offsetof(CLogicRelay, m_bDisabled) == 0x528, "CLogicRelay::m_bDisabled");
static_assert(sizeof(CLogicRelay) == 0x530, "CLogicRelay size");

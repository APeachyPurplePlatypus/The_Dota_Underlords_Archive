#pragma once
// src: RTTI (.?AVCDAC_NPC_Incident@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_NPC_Incident 0x30 [3 fields]).
// Standalone Source 2 server CDAC_NPC_Incident header.

#include <stddef.h>
#include <stdint.h>

#include "tier1/utlvector.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

class CSchemaClassBinding;

// ---- CDAC_NPC_Incident (schema server.dll.json: sizeof 0x30, 3 fields) ----
class CDAC_NPC_Incident {
public:
    CDAC_NPC_Incident()
        : m_nIncidentType(0),
          m_flStartTime(0.0f),
          m_flFinishTime(0.0f),
          m_pSourceUnit(nullptr),
          m_pTargetUnit(nullptr),
          m_flMagnitude(0.0f) {}
    // Inline: the schema Swap (server.dll:0xc2c10) keeps its local incident in registers. ??_G at server.dll:0x2ccad0 (51 B).
    virtual ~CDAC_NPC_Incident() {
        m_pSourceUnit = nullptr;
        m_pTargetUnit = nullptr;
    }
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 1 (class ops server.dll:0xb7e50, op 6)

    // The implicit assignment (server.dll:0x2cc8ac) copies the six members below and leaves +0x14 and +0x2c out: padding.
    uint32_t m_nIncidentType; // +0x08
    float m_flStartTime;      // +0x0c
    float m_flFinishTime;     // +0x10
    void* m_pSourceUnit;      // +0x18
    void* m_pTargetUnit;      // +0x20
    float m_flMagnitude;      // +0x28
};
static_assert(offsetof(CDAC_NPC_Incident, m_flStartTime) == 0x0c, "m_flStartTime");
static_assert(offsetof(CDAC_NPC_Incident, m_flFinishTime) == 0x10, "m_flFinishTime");
static_assert(offsetof(CDAC_NPC_Incident, m_flMagnitude) == 0x28, "m_flMagnitude");
static_assert(sizeof(CDAC_NPC_Incident) == 0x30, "CDAC_NPC_Incident size");

// ---- CDAC_NPC_History (schema server.dll.json: sizeof 0xc020, 1 field; RTTI of the vector type
//      "CUtlVectorFixedGrowable<CDAC_NPC_Incident, 1024>" at server.dll:0x121abb0) ----
class CDAC_NPC_History {
public:
    // server.dll:0x2cc850 (637 B; called at 0x1b6169 after the history is evaluated); guess: name. Drops the incidents
    // whose type is 0 and returns how many are left.
    int RemoveEmptyIncidents();

    uint64_t m_nField0;                                              // +0x00 not a schema field; no reader studied yet
    CUtlVectorFixedGrowable<CDAC_NPC_Incident, 1024> m_vecIncidents; // +0x08 schema
};
static_assert(offsetof(CDAC_NPC_History, m_vecIncidents) == 0x08, "CDAC_NPC_History::m_vecIncidents");
static_assert(sizeof(CDAC_NPC_History) == 0xc020, "CDAC_NPC_History size");

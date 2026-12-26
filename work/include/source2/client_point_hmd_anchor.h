#pragma once
// src: RTTI .?AVC_PointHMDAnchor@@, .?AVC_PointHMDAnchorOverride@@; schema (C_PointHMDAnchor sizeof 0x4e8, 4 fields);
//      inline constructors in the schema class ops client.dll:0x8776e0 / 0x877b10.
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_PointHMDAnchor : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    bool m_bDisabled = false;          // +0x04d8
    float m_flEnableTime = 0.0f;       // +0x04dc
    int32_t m_nPlayerIndex = 0;        // +0x04e0
    int32_t m_nLastSimulateFrame = -1; // +0x04e4
};
static_assert(offsetof(C_PointHMDAnchor, m_bDisabled) == 0x4d8, "C_PointHMDAnchor::m_bDisabled");
static_assert(offsetof(C_PointHMDAnchor, m_nLastSimulateFrame) == 0x4e4, "C_PointHMDAnchor::m_nLastSimulateFrame");
static_assert(sizeof(C_PointHMDAnchor) == 0x4e8, "C_PointHMDAnchor size");

extern void PointHMDAnchor_BaseEntityOnSpawned(C_BaseEntity* pEnt); // src: client.dll:0x7c5380

class C_PointHMDAnchorOverride : public C_PointHMDAnchor {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void OnClientSpawned();                                // slot 9, client.dll:0x877aa0 (98 B)

    static CBaseHandle s_hOverride;                        // src: client.dll:0x10beff8 (the last spawned override); guess: name
};
static_assert(sizeof(C_PointHMDAnchorOverride) == 0x4e8, "C_PointHMDAnchorOverride size");

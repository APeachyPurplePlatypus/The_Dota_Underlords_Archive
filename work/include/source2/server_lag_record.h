#pragma once
// One moment of a player's lag history: LagRecord and its LayerRecord.
// src: stored type name struct LagRecord (server.dll:0xf5a260, in CUtlLinkedList<struct LagRecord,...>::AllocInternal);
//      public Source SDK game/server/player_lagcompensation.cpp (LagRecord, LayerRecord, MAX_LAYER_RECORDS); every offset from
//      the constructor server.dll:0x8f6c10 and from server.dll:0x8fadb0, which fills a record.
#include <stddef.h>
#include <stdint.h>

#include "game_vector_element_types.h"
#include "studio_sequence.h"
#include "tier1/utlvector.h"

const int MAX_LAYER_RECORDS = 15; // src: public SDK name; server.dll:0x8f6c28..0x8f6cdb

struct LayerRecord {
    LayerRecord() : m_sequence(0), m_cycle(0.0f), m_weight(0.0f), m_order(0) {}

    HSequence m_sequence; // +0x00
    float m_cycle;        // +0x04
    float m_weight;       // +0x08
    int m_order;          // +0x0c
};
static_assert(sizeof(LayerRecord) == 0x10, "LayerRecord size");

struct LagRecord {
    LagRecord(); // src: server.dll:0x8f6c10

    int m_fFlags;                                                    // +0x000 bit 0: the player is alive (0x8faeb1)
    Vector m_vecOrigin;                                              // +0x004
    QAngle m_vecAngles;                                              // +0x010
    Vector m_vecMinsPreScaled;                                       // +0x01c
    Vector m_vecMaxsPreScaled;                                       // +0x028
    float m_flSimulationTime;                                        // +0x034
    LayerRecord m_layerRecords[MAX_LAYER_RECORDS];                   // +0x038
    HSequence m_masterSequence;                                      // +0x128
    float m_masterCycle;                                             // +0x12c
    CUtlVectorFixedGrowable<matrix3x4a_t, 32> m_vecHitboxTransforms; // +0x130 filled by server.dll:0x78c800; guess: name
};
static_assert(offsetof(LagRecord, m_layerRecords) == 0x038, "LagRecord::m_layerRecords");
static_assert(offsetof(LagRecord, m_masterSequence) == 0x128, "LagRecord::m_masterSequence");
static_assert(offsetof(LagRecord, m_vecHitboxTransforms) == 0x130, "LagRecord::m_vecHitboxTransforms");
static_assert(sizeof(LagRecord) == 0x750, "LagRecord size");

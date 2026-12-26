#pragma once
// Step simulation of the server entities (public Source SDK game/server/baseentity.h StepSimulationData; the data object moved to
// the entity system here).
#include <stddef.h>
#include <stdint.h>

#include "mathlib_types.h"
#include "tier1/utllinkedlist.h"

class CBaseEntity;
class CEntityIdentity;

// guess: names. src: server.dll:0x7df34b..0x7df36b prints "[pre-disc]" and "[post-disc]" for them.
enum StepDiscontinuity_t { STEP_PRE_DISCONTINUITY = 1, STEP_POST_DISCONTINUITY = 2 };

// src: the type name of the list (RTTI, AllocInternal 0x7e41c0); the nodes have 36 bytes of data and two 16-bit links.
struct StepSimulationStep {
    Vector m_vecOrigin;
    Quaternion m_qRotation;
    int m_nTick;
    int m_nKind; // a StepDiscontinuity_t or another value
};

// src: RTTI - server.dll:0x76ad50, slot 3
// Field meanings inferred from the initialization at server.dll:0x76aed6.
struct StepSimulationData {
    void AddToHistory(const StepSimulationStep& step); // server.dll:0x7df050 guess: name
    void DumpHistory(int nNewSteps);                     // server.dll:0x7df200 guess: name

    int m_nLastTick;
    CBaseEntity* m_pEntity;
    void* m_pSceneNode;
    Vector m_vecOrigin;
    QAngle m_angRotation;
    uint16_t m_cellX; // +0x30 the cell that is sent with the origin (server.dll:0x769944)
    uint16_t m_cellY; // +0x32 (0x768bc6)
    uint16_t m_cellZ; // +0x34 (0x768923)
    CUtlLinkedList<StepSimulationStep> m_History;
    Vector m_vecLastOrigin;
    Quaternion m_qLastRotation;
    int m_nLastUpdate;
    float m_flLastTime;
    bool m_bOriginChanged;
    bool m_bAnglesChanged;
};

static_assert(offsetof(StepSimulationData, m_History) == 0x38, "step history");
static_assert(sizeof(StepSimulationData) == 0x88, "step data allocation");
static_assert(offsetof(StepSimulationData, m_cellX) == 0x30, "step cell");
static_assert(offsetof(StepSimulationData, m_angRotation) == 0x24, "step angles");
static_assert(offsetof(StepSimulationData, m_bAnglesChanged) == 0x85, "step angles flag");

// src: public Source SDK public/const.h MoveType_t (the walker types; the value 3 is compared at server.dll:0x7565de)
enum MoveType_t {
    MOVETYPE_NONE = 0,
    MOVETYPE_ISOMETRIC,
    MOVETYPE_WALK,
    MOVETYPE_STEP,
};

// guess: name and value. The data object type that server.dll:0x7565f0 asks for.
enum EntityDataObjectType_t {
    STEPSIMULATION = 1, // src: public Source SDK game/server/entitylist_base.h
};

// The data object of the entity with this type, null without one. src: server.dll:0xb155b0; guess: name
void* GetEntityDataObject(const CEntityIdentity* pIdentity, int nType);

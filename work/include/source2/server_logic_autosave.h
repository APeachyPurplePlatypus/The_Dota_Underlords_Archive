#pragma once
// src: schema (work/schemas/server.dll.json: CLogicAutosave 0x450, 3 fields, base CLogicalEntity); RTTI
//      .?AVCLogicAutosave@@; input names from the data description (0x886540); Source SDK 2013
//      game/server/logicentities.cpp.
#include "server_entities.h"

class CLogicAutosave : public CLogicalEntity {
public:
    void InputSave(inputdata_t& inputdata);          // src: server.dll:0x886870
    void InputSaveDangerous(inputdata_t& inputdata); // src: server.dll:0x8868b0

    bool m_bForceNewLevelUnit;    // +0x440
    int32_t m_minHitPoints;       // +0x444
    int32_t m_minHitPointsToCommit; // +0x448
};
static_assert(offsetof(CLogicAutosave, m_bForceNewLevelUnit) == 0x440, "CLogicAutosave::m_bForceNewLevelUnit");
static_assert(sizeof(CLogicAutosave) == 0x450, "CLogicAutosave size");

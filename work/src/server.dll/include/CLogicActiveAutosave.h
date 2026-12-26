#pragma once
// src: RTTI (.?AVCLogicActiveAutosave@@ in server.dll); schema (work/schemas/server.dll.json:
//      CLogicActiveAutosave 0x460 [4 fields], base CLogicAutosave 0x450 [3 fields], base CLogicalEntity 0x440);
//      str ("TriggerHitPoints", "SaveThink", "m_flTimeToTrigger", "m_flDangerousTime", "m_flStartTime",
//           "InputEnable", "InputDisable"); datadesc registration at server.dll:0x887135.
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

void CLogicActiveAutosave_SaveThink(); // src: str "SaveThink" server.dll:0x886e20

class CLogicAutosave : public CLogicalEntity {
public:
    uint32_t m_bForceNewLevelUnit; // +0x440
    uint32_t m_minHitPoints;       // +0x444
    uint64_t m_minHitPointsToCommit; // +0x448
};
static_assert(sizeof(CLogicAutosave) == 0x450, "CLogicAutosave size");

class CLogicActiveAutosave : public CLogicAutosave {
public:
    void InputEnable(inputdata_t& inputdata); // server.dll:0x886d90 (132 B)

    uint32_t m_TriggerHitPoints; // +0x450
    float m_flTimeToTrigger;     // +0x454
    float m_flStartTime;         // +0x458
    float m_flDangerousTime;     // +0x45c
};
static_assert(offsetof(CLogicActiveAutosave, m_flStartTime) == 0x458, "CLogicActiveAutosave::m_flStartTime");
static_assert(sizeof(CLogicActiveAutosave) == 0x460, "CLogicActiveAutosave size");

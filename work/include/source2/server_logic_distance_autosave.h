#pragma once
// src: RTTI (.?AVCLogicDistanceAutosave@@ in server.dll); schema (work/schemas/server.dll.json: CLogicDistanceAutosave 0x458,
//      base CLogicalEntity 0x440); data description server.dll:0x8874f0; public Source SDK game/server/logicentities.cpp.
#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

class CLogicDistanceAutosave : public CLogicalEntity {
public:
    bool CanSave();                         // server.dll:0x887970 (388 B); guess: name
    void InputSave(inputdata_t& inputdata); // server.dll:0x887b00 (211 B)

    CUtlSymbolLarge m_iszTargetEntity; // +0x440
    float m_flDistanceToPlayer;        // +0x448
    bool m_bForceNewLevelUnit;         // +0x44c
    bool m_bCheckCough;                // +0x44d
    bool m_bThinkDangerous;            // +0x44e
    float m_flDangerousTime;           // +0x450
};
static_assert(offsetof(CLogicDistanceAutosave, m_iszTargetEntity) == 0x440, "CLogicDistanceAutosave::m_iszTargetEntity");
static_assert(offsetof(CLogicDistanceAutosave, m_bThinkDangerous) == 0x44e, "CLogicDistanceAutosave::m_bThinkDangerous");
static_assert(offsetof(CLogicDistanceAutosave, m_flDangerousTime) == 0x450, "CLogicDistanceAutosave::m_flDangerousTime");
static_assert(sizeof(CLogicDistanceAutosave) == 0x458, "CLogicDistanceAutosave size");

#pragma once
// src: RTTI CPhysMotor; schema (work/schemas/server.dll.json: CPhysMotor 0x490 [7 fields], base CLogicalEntity 0x440)
// Own declaration up to m_lastTime with the datadesc input handler (the shared server_phys_motor.h is frozen).
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "pose_controller_inputs.h"

class CPhysMotor : public CLogicalEntity {
public:
    CUtlSymbolLarge m_nameAttach;     // +0x440
    CBaseHandle m_hAttachedObject;    // +0x448
    float m_spinUp;                   // +0x44c
    float m_additionalAcceleration;   // +0x450
    float m_angularAcceleration;      // +0x454
    float m_lastTime;                 // +0x458

    void CalculateAcceleration();
    void InputSetTargetSpeed(const CEntityInputData& inputdata); // src: str "InputSetTargetSpeed" (datadesc, server.dll:0x8a0340)
};
static_assert(offsetof(CPhysMotor, m_hAttachedObject) == 0x448, "CPhysMotor::m_hAttachedObject");
static_assert(offsetof(CPhysMotor, m_spinUp) == 0x44c, "CPhysMotor::m_spinUp");
static_assert(offsetof(CPhysMotor, m_lastTime) == 0x458, "CPhysMotor::m_lastTime");

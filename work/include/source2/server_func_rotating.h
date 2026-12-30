#pragma once
// src: RTTI (.?AVCFuncRotating@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFuncRotating 0x6a0 [14 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CFuncRotating header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "snd_op_event_guid.h"

bool VariantToFloat(const CEntityKeyValues::KeyValueInfo_t* pValue, float* pOut); // src: server.dll:0x3c2130
void BaseModelEntityApplySpawnKeyValues(CBaseModelEntity* pSelf, const CEntityKeyValues* pKV); // src: server.dll:0x704540; guess: name

// ---- CFuncRotating (schema server.dll.json: sizeof 0x6a0, 14 fields, base CBaseModelEntity 0x638) ----
class CFuncRotating : public CBaseModelEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x7f7de0 (1574 B, 8 chained chunks)
    uint32_t GetHierarchyTransmitFlags() override; // server.dll:0x7f8410 (205 B)
    // src: Source SDK 2013 game/server/bmodels.cpp (class CFuncRotating); input names from the data description
    //      server.dll:0x7f6f40
    void Blocked(CBaseEntity* pOther) override;         // slot 121 (+0x3c8), server.dll:0x7f9830
    void HurtTouch(CBaseEntity* pOther);                // server.dll:0x7f85a0
    void RotatingUse(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value); // server.dll:0x7f9530
    void RampPitchVol();                                // server.dll:0x7f87a0
    void UpdateSpeed(float flNewSpeed);                 // server.dll:0x7f8b20
    void SpinUpMove();                                  // server.dll:0x7f8f90
    void SpinDownMove();                                // server.dll:0x7f90a0
    void ReverseMove();                                 // server.dll:0x7f91c0
    void RotateMove();                                  // server.dll:0x7f92d0
    void SetTargetSpeed(float flSpeed);                 // server.dll:0x7f9440
    float GetNextMoveInterval() const {
        if (m_bStopAtStartPos)
            return gpGlobals->m_flTickInterval; // TICK_INTERVAL
        return 0.1f;
    }
    void InputStopAtStartPos(inputdata_t& inputdata);   // server.dll:0x7f9740 (input "StopAtStartPos")
    bool SpinDown(float flTargetSpeed); // SDK member; expanded in SpinDownMove (0x7f90a0) and ReverseMove (0x7f91c0), body in work/src/server.dll/0x7f8f90_CFuncRotating_Moves.cpp

    Vector m_vecMoveAng;          // +0x638
    float m_flFanFriction;        // +0x644
    float m_flAttenuation;        // +0x648
    float m_flVolume;             // +0x64c
    float m_flTargetSpeed;        // +0x650
    float m_flMaxSpeed;           // +0x654
    float m_flBlockDamage;        // +0x658
    uint32_t m_nBlockDamageRest;  // +0x65c
    CUtlSymbolLarge m_NoiseRunning; // +0x660
    bool m_bReversed;             // +0x668 (schema bool; SetTargetSpeed 0x7f9446 `cmp byte`)
    SndOpEventGuid_t m_nNoiseRunningGuid; // +0x66c
    QAngle m_angStart;            // +0x674
    bool m_bStopAtStartPos;       // +0x680 (schema bool; 0x7f9751 `mov byte`)
    Vector m_vecClientOrigin;     // +0x684
    QAngle m_vecClientAngles;     // +0x690
    uint32_t m_nClientAnglesRest; // +0x69c
};
static_assert(offsetof(CFuncRotating, m_vecMoveAng) == 0x638, "CFuncRotating::m_vecMoveAng");
static_assert(offsetof(CFuncRotating, m_flTargetSpeed) == 0x650, "CFuncRotating::m_flTargetSpeed");
static_assert(offsetof(CFuncRotating, m_angStart) == 0x674, "CFuncRotating::m_angStart");
static_assert(offsetof(CFuncRotating, m_vecClientOrigin) == 0x684, "CFuncRotating::m_vecClientOrigin");
static_assert(sizeof(CFuncRotating) == 0x6a0, "CFuncRotating size");

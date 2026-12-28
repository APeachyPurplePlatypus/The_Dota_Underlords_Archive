#pragma once
// src: RTTI (.?AVCTriggerSndSosOpvar@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerSndSosOpvar 0xb48 [15 fields], base CBaseTrigger 0x7e0);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CTriggerSndSosOpvar header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

namespace TriggerSndSosOpvarDetail {
void BaseTriggerSpawn(CBaseTrigger* pSelf); // src: server.dll:0x9700d0
} // namespace TriggerSndSosOpvarDetail

// ---- CTriggerSndSosOpvar (schema server.dll.json: sizeof 0xb48, 15 fields, base CBaseTrigger 0x7e0) ----
class CTriggerSndSosOpvar : public CBaseTrigger {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void InitOpvar(); // src: server.dll:0x9730a0
    void Spawn();     // server.dll:0x9732d0 (27 B)
    void UpdateOpvar(); // server.dll:0x9737e0; guess: name
    void WaitOver();    // src: server.dll:0x835590 (shared body); guess: name, as CTriggerMultiple::MultiWaitOver

    CUtlVector<CBaseHandle> m_hTouchingPlayers; // +0x7e0..+0x7f8
    Vector m_flPosition;                        // +0x7f8
    float m_flCenterSize;                       // +0x804
    float m_flMinVal;                           // +0x808
    float m_flMaxVal;                           // +0x80c
    float m_flWait;                             // +0x810
    CUtlSymbolLarge m_opvarName = { nullptr };                // +0x818
    CUtlSymbolLarge m_stackName = { nullptr };                // +0x820
    CUtlSymbolLarge m_operatorName = { nullptr };             // +0x828
    bool m_bVolIs2D;                            // +0x830
    char m_opvarNameChar[256];                  // +0x831
    char m_stackNameChar[256];                  // +0x931
    char m_operatorNameChar[256];               // +0xa31
    Vector m_VecNormPos;                        // +0xb34
    float m_flNormCenterSize;                   // +0xb40
};
static_assert(offsetof(CTriggerSndSosOpvar, m_hTouchingPlayers) == 0x7e0, "m_hTouchingPlayers");
static_assert(offsetof(CTriggerSndSosOpvar, m_flPosition) == 0x7f8, "m_flPosition");
static_assert(offsetof(CTriggerSndSosOpvar, m_flCenterSize) == 0x804, "m_flCenterSize");
static_assert(offsetof(CTriggerSndSosOpvar, m_flMinVal) == 0x808, "m_flMinVal");
static_assert(offsetof(CTriggerSndSosOpvar, m_flMaxVal) == 0x80c, "m_flMaxVal");
static_assert(offsetof(CTriggerSndSosOpvar, m_opvarName) == 0x818, "m_opvarName");
static_assert(offsetof(CTriggerSndSosOpvar, m_stackName) == 0x820, "m_stackName");
static_assert(offsetof(CTriggerSndSosOpvar, m_operatorName) == 0x828, "m_operatorName");
static_assert(offsetof(CTriggerSndSosOpvar, m_bVolIs2D) == 0x830, "m_bVolIs2D");
static_assert(offsetof(CTriggerSndSosOpvar, m_opvarNameChar) == 0x831, "m_opvarNameChar");
static_assert(offsetof(CTriggerSndSosOpvar, m_stackNameChar) == 0x931, "m_stackNameChar");
static_assert(offsetof(CTriggerSndSosOpvar, m_operatorNameChar) == 0xa31, "m_operatorNameChar");
static_assert(offsetof(CTriggerSndSosOpvar, m_VecNormPos) == 0xb34, "m_VecNormPos");
static_assert(offsetof(CTriggerSndSosOpvar, m_flNormCenterSize) == 0xb40, "m_flNormCenterSize");
static_assert(sizeof(CTriggerSndSosOpvar) == 0xb48, "CTriggerSndSosOpvar size");

#pragma once
// src: RTTI CMathCounter; schema (work/schemas/server.dll.json: CMathCounter sizeof 0x540, 11 fields, base
//      CLogicalEntity 0x440); datadesc at server.dll:0x882e10 (str "InputGetValue"/"GetValue" -> 0x884290).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../../include/source2/server_entities.h"
#include "w176_entity_io.h"

__declspec(dllimport) void DevMsg(const char* pMsgFormat, ...); // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ

const char* FUN_b155d0(CEntityIdentity* pIdentity); // src: server.dll:0xb155d0 (entity debug name; name unknown)

class CMathCounter : public CLogicalEntity {
public:
    void InputAdd(inputdata_t& inputdata);                         // server.dll:0x883ea0
    void InputDivide(inputdata_t& inputdata);                      // server.dll:0x883f30
    void InputMultiply(inputdata_t& inputdata);                    // server.dll:0x884030
    void InputSetValue(inputdata_t& inputdata);                    // server.dll:0x8840c0
    void InputSetValueNoFire(inputdata_t& inputdata);              // server.dll:0x884120
    void InputSubtract(inputdata_t& inputdata);                    // server.dll:0x884200
    void InputSetHitMax(inputdata_t& inputdata);                   // server.dll:0x883da0
    void InputSetHitMin(inputdata_t& inputdata);                   // server.dll:0x883e20
    void UpdateOutValue(CBaseEntity* pActivator, float fNewValue); // server.dll:0x884370

    const char* GetDebugName() const { return FUN_b155d0(m_pEntity); }

    void InputGetValue(inputdata_t& inputdata); // server.dll:0x884290

    float m_flMin;                                 // +0x440
    float m_flMax;                                 // +0x444
    bool m_bHitMin;                                // +0x448
    bool m_bHitMax;                                // +0x449
    bool m_bDisabled;                              // +0x44a
    CEntityOutputTemplate<float> m_OutValue;       // +0x450
    CEntityOutputTemplate<float> m_OnGetValue;     // +0x478
    CEntityIOOutput m_OnHitMin;                    // +0x4a0
    CEntityIOOutput m_OnHitMax;                    // +0x4c8
    CEntityIOOutput m_OnChangedFromMin;            // +0x4f0
    CEntityIOOutput m_OnChangedFromMax;            // +0x518
};
static_assert(offsetof(CMathCounter, m_OutValue) == 0x450, "CMathCounter::m_OutValue");
static_assert(offsetof(CMathCounter, m_OnGetValue) == 0x478, "CMathCounter::m_OnGetValue");
static_assert(offsetof(CMathCounter, m_OnChangedFromMax) == 0x518, "CMathCounter::m_OnChangedFromMax");
static_assert(sizeof(CMathCounter) == 0x540, "CMathCounter size");

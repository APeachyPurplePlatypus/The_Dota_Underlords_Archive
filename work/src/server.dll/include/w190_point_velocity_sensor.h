#pragma once
// src: RTTI .?AVCPointVelocitySensor@@ (vtable server.dll:0xf70008, slot 123 = Think);
//      schema CPointVelocitySensor (work/schemas/server.dll.json: sizeof 0x488, base CPointEntity).
// Entity handle lookups through include/w174_dac_entity_lookup.h (shared CBaseHandle::Get() gives other bytes).
#include "w174_dac_entity_lookup.h"

// ---- CPointVelocitySensor (schema server.dll.json: sizeof 0x488, 6 fields; declared up to m_bEnabled) ----
class CPointVelocitySensor : public CPointEntity {
public:
    void Think() override; // vtable slot 123 (+0x3d8), server.dll:0x914470
    void Activate(int nActivateType); // vtable slot 9, server.dll:0x914250
    void FUN_914530();     // server.dll:0x914530 (called from Think while enabled; SDK name SampleVelocity)

    CHandle<CBaseEntity> m_hTargetEntity; // +0x440
    Vector m_vecAxis;                     // +0x444
    bool m_bEnabled;                      // +0x450
};
static_assert(offsetof(CPointVelocitySensor, m_hTargetEntity) == 0x440, "CPointVelocitySensor::m_hTargetEntity");
static_assert(offsetof(CPointVelocitySensor, m_vecAxis) == 0x444, "CPointVelocitySensor::m_vecAxis");
static_assert(offsetof(CPointVelocitySensor, m_bEnabled) == 0x450, "CPointVelocitySensor::m_bEnabled");

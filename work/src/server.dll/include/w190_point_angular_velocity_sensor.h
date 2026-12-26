#pragma once
// src: RTTI .?AVCPointAngularVelocitySensor@@ (vtable server.dll:0xf706a0, slot 123 = Think);
//      schema CPointAngularVelocitySensor (work/schemas/server.dll.json: sizeof 0x568, 16 fields, base CPointEntity);
//      str "g_debug_angularsensor" (ConVar server.dll:0x128aa00, registered at 0x7d820).
// Entity handle lookups through include/w174_dac_entity_lookup.h, outputs through include/w176_entity_io.h.
#include "w174_dac_entity_lookup.h"
#include "w176_entity_io.h"

extern ConVar g_debug_angularsensor; // src: server.dll:0x128aa00 (str "g_debug_angularsensor")

// Compare result before the first sample (shipped compares m_nLastCompareResult with -2).
// guess: Source SDK pointanglesensor.cpp name
#define AVELOCITY_SENSOR_NO_LAST_RESULT -2

class CPointAngularVelocitySensor : public CPointEntity {
public:
    void Think(); // vtable slot 123 (+0x3d8), server.dll:0x913350

    float FUN_913010(CBaseEntity* pEntity);                   // server.dll:0x913010 (SDK name SampleAngularVelocity)
    void FUN_912ac0();                                        // server.dll:0x912ac0 (SDK name DrawDebugLines)
    void FUN_913910(int nCompareResult, CBaseEntity* pActivator); // server.dll:0x913910 (SDK name FireCompareOutput)

    // Samples the target's angular velocity, fires m_AngularVelocity when it changed and
    // returns 1 / 0 / -1 for above / equal to / below the threshold (SDK name CompareToThreshold).
    int CompareToThreshold(CBaseEntity* pEntity, float flThreshold, bool bFireVelocityOutput);

    CHandle<CBaseEntity> m_hTargetEntity;                 // +0x440
    float m_flThreshold;                                  // +0x444
    int32_t m_nLastCompareResult;                         // +0x448
    int32_t m_nLastFireResult;                            // +0x44c
    float m_flFireTime;                                   // +0x450
    float m_flFireInterval;                               // +0x454
    float m_flLastAngVelocity;                            // +0x458
    QAngle m_lastOrientation;                             // +0x45c
    Vector m_vecAxis;                                     // +0x468
    bool m_bUseHelper;                                    // +0x474
    CEntityOutputTemplate<float> m_AngularVelocity;       // +0x478
    CEntityIOOutput m_OnLessThan;                         // +0x4a0
    CEntityIOOutput m_OnLessThanOrEqualTo;                // +0x4c8
    CEntityIOOutput m_OnGreaterThan;                      // +0x4f0
    CEntityIOOutput m_OnGreaterThanOrEqualTo;             // +0x518
    CEntityIOOutput m_OnEqualTo;                          // +0x540
};
static_assert(offsetof(CPointAngularVelocitySensor, m_flThreshold) == 0x444, "m_flThreshold");
static_assert(offsetof(CPointAngularVelocitySensor, m_flLastAngVelocity) == 0x458, "m_flLastAngVelocity");
static_assert(offsetof(CPointAngularVelocitySensor, m_vecAxis) == 0x468, "m_vecAxis");
static_assert(offsetof(CPointAngularVelocitySensor, m_AngularVelocity) == 0x478, "m_AngularVelocity");
static_assert(offsetof(CPointAngularVelocitySensor, m_OnEqualTo) == 0x540, "m_OnEqualTo");
static_assert(sizeof(CPointAngularVelocitySensor) == 0x568, "CPointAngularVelocitySensor size");

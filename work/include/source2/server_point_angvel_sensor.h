#pragma once
// src: RTTI (.?AVCPointAngularVelocitySensor@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPointAngularVelocitySensor 0x568 [16 fields], base CPointEntity);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPointAngularVelocitySensor header.

#include <stddef.h>
#include <stdint.h>
#include <math.h>

#include "server_entities.h"
#include "entity_io.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

extern QAngle g_AngVelSensorQAngleZero; // src: server.dll:0x12557b0

bool Server_AngVelKVHasKey(CEntityKeyValues* pKV, uint32_t nKeyHash);    // src: server.dll:0xb38060
void Server_AngVelKVRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38390
void Server_AngVelBaseSpawn(CBaseEntity* pSelf, CEntityKeyValues* pKV);  // src: server.dll:0x7d94a0

// ---- CPointAngularVelocitySensor (schema server.dll.json: sizeof 0x568, 16 fields, base CPointEntity) ----
class CPointAngularVelocitySensor : public CBaseEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x912850 (268 B)
    void Activate(int nActivateType);  // server.dll:0x912960 (348 B, slot 9)
    void Think() override;             // slot 123, server.dll:0x913350 (652 B)
    void InputTest(inputdata_t& inputdata);             // server.dll:0x913840 (197 B)
    void InputTestWithInterval(inputdata_t& inputdata); // server.dll:0x9135e0 (596 B)

    float SampleAngularVelocity(CBaseEntity* pEntity); // server.dll:0x913010 (827 B), Source SDK name
    int CompareToThreshold(CBaseEntity* pEntity, float flThreshold, bool bFireVelocityOutput); // expanded in the three callers
    void FireCompareOutput(int nCompareResult, CEntityInstance* pActivator); // server.dll:0x913910 (317 B)
    void DrawDebugLines();                                                   // server.dll:0x912ac0

    CBaseHandle m_hTargetEntity;          // +0x440
    float m_flThreshold;                  // +0x444
    int32_t m_nLastCompareResult;         // +0x448
    int32_t m_nLastFireResult;            // +0x44c
    float m_flFireTime;                   // +0x450
    float m_flFireInterval;               // +0x454
    float m_flLastAngVelocity;            // +0x458
    QAngle m_lastOrientation;             // +0x45c..+0x468
    Vector m_vecAxis;                     // +0x468..+0x474
    bool m_bUseHelper;                    // +0x474
    uint8_t m_nAlign475[3];               // +0x475..+0x478
    CEntityOutputTemplate<float> m_AngularVelocity; // +0x478..+0x4a0
    CEntityOutput m_OnLessThan;           // +0x4a0..+0x4c8
    CEntityOutput m_OnLessThanOrEqualTo;  // +0x4c8..+0x4f0
    CEntityOutput m_OnGreaterThan;        // +0x4f0..+0x518
    CEntityOutput m_OnGreaterThanOrEqualTo; // +0x518..+0x540
    CEntityOutput m_OnEqualTo;            // +0x540..+0x568
};
static_assert(offsetof(CPointAngularVelocitySensor, m_hTargetEntity) == 0x440, "CPointAngularVelocitySensor::m_hTargetEntity");
static_assert(offsetof(CPointAngularVelocitySensor, m_flThreshold) == 0x444, "CPointAngularVelocitySensor::m_flThreshold");
static_assert(offsetof(CPointAngularVelocitySensor, m_lastOrientation) == 0x45c, "CPointAngularVelocitySensor::m_lastOrientation");
static_assert(offsetof(CPointAngularVelocitySensor, m_AngularVelocity) == 0x478, "CPointAngularVelocitySensor::m_AngularVelocity");
static_assert(offsetof(CPointAngularVelocitySensor, m_OnEqualTo) == 0x540, "CPointAngularVelocitySensor::m_OnEqualTo");
static_assert(sizeof(CPointAngularVelocitySensor) == 0x568, "CPointAngularVelocitySensor size");

extern ConVar g_debug_angularsensor; // src: server.dll:0x128aa00 (str "g_debug_angularsensor")

// The value m_nLastFireResult has before anything was fired.
#define AVELOCITY_SENSOR_NO_LAST_RESULT -2

//-----------------------------------------------------------------------------
// Compares the given entity's angular velocity to the threshold velocity.
// Returns -1 if less than, 0 if equal to, or 1 if greater than the threshold.
//-----------------------------------------------------------------------------
inline int CPointAngularVelocitySensor::CompareToThreshold(CBaseEntity* pEntity, float flThreshold, bool bFireVelocityOutput)
{
    if (pEntity == nullptr) {
        return 0;
    }

    float flAngVelocity = SampleAngularVelocity(pEntity);

    if (g_debug_angularsensor.GetBool()) {
        DrawDebugLines();
    }

    if (bFireVelocityOutput && (flAngVelocity != m_flLastAngVelocity)) {
        m_AngularVelocity.Set(flAngVelocity, pEntity, this);
        m_flLastAngVelocity = flAngVelocity;
    }

    if (flAngVelocity > flThreshold) {
        return 1;
    }

    if (flAngVelocity == flThreshold) {
        return 0;
    }

    return -1;
}

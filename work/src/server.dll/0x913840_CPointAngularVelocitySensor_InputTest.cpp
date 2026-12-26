// src: RTTI (.?AVCPointAngularVelocitySensor@@ in server.dll);
//      datamap (server.dll:0x911e20 "InputTest" -> 0x913840);
//      schema (work/schemas/server.dll.json: CPointAngularVelocitySensor m_hTargetEntity +0x440, m_flThreshold +0x444);
//      Source SDK 2013 game/server/point_angularvelocitysensor.cpp CPointAngularVelocitySensor::InputTest.
// Reconstructed Source 2 server CPointAngularVelocitySensor::InputTest (server.dll:0x913840, 197 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "include/w174_dac_entity_lookup.h"

extern ConVar* g_pDebugAngVelSensor; // src: guess - server.dll:0x128aa38

class CPointAngularVelocitySensor : public CPointEntity {
public:
    float SampleVelocity(CBaseEntity* pEntity);                            // src: guess - server.dll:0x913010
    void DrawDebugOverlay();                                               // src: guess - server.dll:0x912ac0
    void FireCompareOutput(int nCompareResult, CEntityInstance* pActivator); // src: guess - server.dll:0x913910
    void InputTest(inputdata_t& inputdata);                                // src: datamap - server.dll:0x913840 (197 B)

    int CompareToThreshold(CBaseEntity* pEntity, float flThreshold);

    CBaseHandle m_hTargetEntity;            // +0x440
    float m_flThreshold;                    // +0x444
    int32_t m_nLastCompareResult;           // +0x448
    int32_t m_nLastFireResult;              // +0x44c
    float m_flFireTime;                     // +0x450
    float m_flFireInterval;                 // +0x454
    float m_flLastAngVelocity;              // +0x458
    QAngle m_lastOrientation;               // +0x45c
    Vector m_vecAxis;                       // +0x468
    bool m_bUseHelper;                      // +0x474
    uint8_t m_nAlign475[3];                 // +0x475
    CEntityOutput m_AngularVelocity;        // +0x478
    CEntityOutput m_OnLessThan;             // +0x4a0
    CEntityOutput m_OnLessThanOrEqualTo;    // +0x4c8
    CEntityOutput m_OnGreaterThan;          // +0x4f0
    CEntityOutput m_OnGreaterThanOrEqualTo; // +0x518
    CEntityOutput m_OnEqualTo;              // +0x540
};
static_assert(offsetof(CPointAngularVelocitySensor, m_hTargetEntity) == 0x440, "CPointAngularVelocitySensor::m_hTargetEntity");
static_assert(offsetof(CPointAngularVelocitySensor, m_flThreshold) == 0x444, "CPointAngularVelocitySensor::m_flThreshold");
static_assert(sizeof(CPointAngularVelocitySensor) == 0x568, "CPointAngularVelocitySensor size");

inline int CPointAngularVelocitySensor::CompareToThreshold(CBaseEntity* pEntity, float flThreshold) {
    if (pEntity == nullptr) {
        return 0;
    }

    float flAngVel = SampleVelocity(pEntity);
    if (g_pDebugAngVelSensor->m_nValue != 0) {
        DrawDebugOverlay();
    }

    if (flAngVel > flThreshold) {
        return 1;
    }
    if (flAngVel == flThreshold) {
        return 0;
    }
    return -1;
}

// server.dll:0x913840 (197 B)
void CPointAngularVelocitySensor::InputTest(inputdata_t& inputdata) {
    int nCompareResult = CompareToThreshold(EntityFromHandle(m_hTargetEntity), m_flThreshold);
    FireCompareOutput(nCompareResult, inputdata.pActivator);
}

// src: RTTI (.?AVCPointAngularVelocitySensor@@ in server.dll);
//      called by CPointAngularVelocitySensor::InputTest (server.dll:0x913840);
//      schema (work/schemas/server.dll.json: CPointAngularVelocitySensor 0x568, outputs +0x4a0..+0x540);
//      Source SDK 2013 game/server/point_angularvelocitysensor.cpp CPointAngularVelocitySensor::FireCompareOutput.
// Reconstructed Source 2 server CPointAngularVelocitySensor::FireCompareOutput (server.dll:0x913910, 317 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"
#include "../../include/source2/entity_io.h"

class CPointAngularVelocitySensor : public CPointEntity {
public:
    void FireCompareOutput(int nCompareResult, CEntityInstance* pActivator); // src: Source SDK - server.dll:0x913910 (317 B)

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
    CEntityOutputTemplate<float> m_AngularVelocity; // +0x478
    CEntityIOOutput m_OnLessThan;           // +0x4a0
    CEntityIOOutput m_OnLessThanOrEqualTo;  // +0x4c8
    CEntityIOOutput m_OnGreaterThan;        // +0x4f0
    CEntityIOOutput m_OnGreaterThanOrEqualTo; // +0x518
    CEntityIOOutput m_OnEqualTo;            // +0x540
};
static_assert(offsetof(CPointAngularVelocitySensor, m_OnLessThan) == 0x4a0, "CPointAngularVelocitySensor::m_OnLessThan");
static_assert(offsetof(CPointAngularVelocitySensor, m_OnEqualTo) == 0x540, "CPointAngularVelocitySensor::m_OnEqualTo");
static_assert(sizeof(CPointAngularVelocitySensor) == 0x568, "CPointAngularVelocitySensor size");

// server.dll:0x913910 (317 B)
void CPointAngularVelocitySensor::FireCompareOutput(int nCompareResult, CEntityInstance* pActivator) {
    if (nCompareResult == -1) {
        m_OnLessThan.FireOutput(pActivator, this);
        m_OnLessThanOrEqualTo.FireOutput(pActivator, this);
    } else if (nCompareResult == 1) {
        m_OnGreaterThan.FireOutput(pActivator, this);
        m_OnGreaterThanOrEqualTo.FireOutput(pActivator, this);
    } else {
        m_OnEqualTo.FireOutput(pActivator, this);
        m_OnLessThanOrEqualTo.FireOutput(pActivator, this);
        m_OnGreaterThanOrEqualTo.FireOutput(pActivator, this);
    }
}

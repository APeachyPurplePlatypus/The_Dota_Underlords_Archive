// src: RTTI (.?AVCPointAngularVelocitySensor@@ in server.dll);
//      called by CPointAngularVelocitySensor::InputTest (server.dll:0x913840);
//      schema (work/schemas/server.dll.json: CPointAngularVelocitySensor 0x568, outputs +0x4a0..+0x540);
//      Source SDK 2013 game/server/point_angularvelocitysensor.cpp CPointAngularVelocitySensor::FireCompareOutput.
// Reconstructed Source 2 server CPointAngularVelocitySensor::FireCompareOutput (server.dll:0x913910, 317 B).

#include "source2/server_point_angvel_sensor.h"

//-----------------------------------------------------------------------------
// Fires the outputs that belong to the result of the comparison.
//-----------------------------------------------------------------------------
// server.dll:0x913910 (317 B)
void CPointAngularVelocitySensor::FireCompareOutput(int nCompareResult, CEntityInstance* pActivator)
{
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

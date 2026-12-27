// src: RTTI (.?AVCPointAngularVelocitySensor@@ in server.dll);
//      datamap (server.dll:0x911e20 "InputTest" -> 0x913840);
//      schema (work/schemas/server.dll.json: CPointAngularVelocitySensor m_hTargetEntity +0x440, m_flThreshold +0x444);
//      Source SDK 2013 game/server/point_angularvelocitysensor.cpp CPointAngularVelocitySensor::InputTest.
// Reconstructed Source 2 server CPointAngularVelocitySensor::InputTest (server.dll:0x913840, 197 B).

#include "source2/server_point_angvel_sensor.h"
#include "source2/server_entity_handle_lookup.h"

// server.dll:0x913840 (197 B)
void CPointAngularVelocitySensor::InputTest(inputdata_t& inputdata)
{
    int nCompareResult = CompareToThreshold(EntityInstanceFromHandle(g_pEntityList, m_hTargetEntity), m_flThreshold, false);
    FireCompareOutput(nCompareResult, inputdata.pActivator);
}

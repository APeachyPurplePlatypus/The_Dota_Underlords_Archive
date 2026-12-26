// src: RTTI (.?AVCPointAngularVelocitySensor@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_angvel_sensor.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPointAngularVelocitySensor method (1 RVA / 268 B):
//   Spawn (0x912850, 268 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_point_angvel_sensor.h"

// server.dll:0x912850 (268 B)
void CPointAngularVelocitySensor::Spawn(CEntityKeyValues* pKV) {
    if (Server_AngVelKVHasKey(pKV, 0xB20E433Du)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_AngVelKVRemoveKey(pKV, 0xB20E433Du);
    }
    if (Server_AngVelKVHasKey(pKV, 0x158DE25Fu)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_AngVelKVRemoveKey(pKV, 0x158DE25Fu);
    }
    Server_AngVelBaseSpawn(this, pKV);
    m_flThreshold = fabsf(m_flThreshold);
    m_nLastFireResult = -2;
    m_nLastCompareResult = -2;
    m_lastOrientation.x = g_AngVelSensorQAngleZero.x;
    m_lastOrientation.y = g_AngVelSensorQAngleZero.y;
    m_lastOrientation.z = g_AngVelSensorQAngleZero.z;
}

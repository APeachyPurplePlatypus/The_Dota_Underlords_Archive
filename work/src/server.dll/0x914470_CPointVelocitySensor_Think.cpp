// src: RTTI .?AVCPointVelocitySensor@@ (vtable slot 123 = Think); schema CPointVelocitySensor
//      (m_hTargetEntity +0x440, m_bEnabled +0x450).
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w190_point_velocity_sensor.h"

// server.dll:0x914470 (178 B in 3 chunks)
void CPointVelocitySensor::Think()
{
    if (EntityFromHandle(m_hTargetEntity) != nullptr && m_bEnabled) {
        FUN_914530();
        SetNextThink(!gpGlobals ? 0.0f : gpGlobals->GetCurTime(), nullptr);
    }
}

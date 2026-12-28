// src: public Source SDK game/server/point_angularvelocitysensor.cpp; RTTI .?AVCPointAngularVelocitySensor@@ slot 123 (Think).
#include "source2/server_point_angvel_sensor.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_think.h"

// server.dll:0x913350 (652 B)
void CPointAngularVelocitySensor::Think()
{
    if (EntityInstanceFromHandle(g_pEntityList, m_hTargetEntity) != nullptr) {
        int nCompare = CompareToThreshold(EntityInstanceFromHandle(g_pEntityList, m_hTargetEntity), m_flThreshold, true);
        if (nCompare != m_nLastCompareResult) {
            // If we've been in the last fired state again before the interval was over, cancel the pending output.
            if (nCompare == m_nLastFireResult) {
                m_flFireTime = 0;
            } else if (m_nLastCompareResult != AVELOCITY_SENSOR_NO_LAST_RESULT) {
                // The state has changed, set up the timer for firing the output.
                m_flFireTime = CurTime() + m_flFireInterval;
            }

            m_nLastCompareResult = nCompare;
        } else if (m_flFireTime != 0 && CurTime() >= m_flFireTime) {
            // The compare result has held steady long enough, fire the output.
            FireCompareOutput(nCompare, this);
            m_nLastFireResult = nCompare;
            m_flFireTime = 0;
        }

        Entity_SetNextThink(this, CurTime(), ThinkContextToken());
    }
}

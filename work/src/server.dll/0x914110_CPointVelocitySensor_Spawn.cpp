// src: RTTI .?AVCPointVelocitySensor@@ (vtable server.dll:0xf70008, slot 7); public Source SDK
//      game/server/pointvelocitysensor.cpp CPointVelocitySensor::Spawn
#define GAME_DLL
#include "source2/server_point_velocity_sensor.h"
#include "source2/server_point_entity_spawn.h"
#include "source2/mathlib/vector_compare.h"
#include "source2/mathlib/vector_inlines.h"

extern Vector vec3_origin; // src: server.dll:0x12557a0
float VectorNormalize(Vector& vec); // src: server.dll:0xb8f280

// server.dll:0x914110 (316 B)
void CPointVelocitySensor::Spawn(const CEntityKeyValues* pKeyValues) {
    PointEntity_Spawn(this, pKeyValues);

    // The axis is entered as a point in the world: the direction to it from the origin of the sensor is kept.
    if (m_vecAxis != vec3_origin) {
        Vector vecAxis = m_vecAxis - m_pGameSceneNode->GetAbsOrigin();
        VectorNormalize(vecAxis);
        m_vecAxis = vecAxis;
    }
}

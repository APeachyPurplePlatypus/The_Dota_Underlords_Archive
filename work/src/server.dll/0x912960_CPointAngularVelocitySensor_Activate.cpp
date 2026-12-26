// src: RTTI .?AVCPointAngularVelocitySensor@@ slot 9; Source SDK CPointAngularVelocitySensor::Activate.
#include "source2/server_point_angvel_sensor.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_think_context.h"
#include "source2/server_entity_iteration.h" // IdentityFromHandle

void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType); // src: server.dll:0x7d06f0

// server.dll:0x912960 (348 B)
void CPointAngularVelocitySensor::Activate(int nActivateType) {
    BaseEntityActivate(this, nActivateType);
    SetHandlePartsFromEntity(m_hTargetEntity, FindEntityByName(nullptr, m_target));
    if (IdentityFromHandle(m_hTargetEntity))
        EntitySetNextThink(this, !gpGlobals ? 0.0f : gpGlobals->GetCurTime(), ThinkContextHash_t());
}

// src: Source SDK CTraceFilterSimple::SetPassEntity; server.dll:0x3c6ec0
#include "source2/server_entities.h"
#include "source2/entity_spawner.h" // GetEntityRefEHandle
#include "source2/trace_filter_simple.h"

void CTraceFilterSimple::SetPassEntity(CBaseEntity* pPassEntity) {
    m_pPassEnt = pPassEntity;
    if (pPassEntity) {
        m_hEntityToIgnore = GetEntityRefEHandle(pPassEntity);
        m_nHierarchyIdToIgnore = pPassEntity->GetCollisionProp() ? pPassEntity->GetCollisionProp()->m_collisionAttribute.m_nHierarchyId : 0;
    }
}

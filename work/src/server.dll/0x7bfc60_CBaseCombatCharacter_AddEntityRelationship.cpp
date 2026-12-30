// src: RTTI .?AVCBaseCombatCharacter@@ slot 372; public Source SDK game/server/basecombatcharacter.cpp
//      CBaseCombatCharacter::AddEntityRelationship.
#include <limits.h>
#include "source2/server_entity_handle_lookup.h"
#include "source2/entity_handle_parts.h"

// server.dll:0x7bfc60 (619 B)
void CBaseCombatCharacter::AddEntityRelationship(CBaseEntity* pEntity, Disposition_t nDisposition, int nPriority) {
    // First check to see if a relationship has already been declared for this entity
    // If so, update it with the new relationship
    for (int i = m_Relationship.Count() - 1; i >= 0; i--) {
        if (EntityInstanceFromHandle(g_pEntityList, m_Relationship[i].entity) == pEntity) {
            m_Relationship[i].disposition = nDisposition;
            if (nPriority != INT_MIN)
                m_Relationship[i].priority = nPriority;
            return;
        }
    }

    int index = m_Relationship.AddToTail();
    // Add the new entity relationship to our relationship table
    m_Relationship[index].classType = static_cast<Class_T>(0);
    SetHandlePartsFromEntity(m_Relationship[index].entity, pEntity);
    m_Relationship[index].faction = 0;
    m_Relationship[index].disposition = nDisposition;
    m_Relationship[index].priority = (nPriority != INT_MIN) ? nPriority : 0;
}
